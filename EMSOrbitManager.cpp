#pragma warning(disable:4786)
#define WIN32_LEAN_AND_MEAN // To prevent conflict with ActiveMQ class decaf::lang::Thread and defines in winspool.h

#include <windows.h>

#include <math.h>
#include "esecdesc.h"

#include <activemq/library/ActiveMQCPP.h>
#include "ccbootstrap.h"
#include <xercesc/util/PlatformUtils.hpp>
#include "LPConfigCL.h"
#include "meosysclient.h"
#include "satclient.h"

#include "mqproducer.h"

#define INITGUID
#include <initguid.h>
#include "EMSOMSERVICE.h"
#include "aobjbase.h"
#include "emspipe.h"
//#include "EMSOMMSGS.h"
#include "mastmsgs.h"
#include "messages.h"
#include "leodefns.h"
#include "EMSCLOCK.h"
#include "convutility.h"
#include "EMSSATX.h"
#include "EMSOMConfig.h"
#include "LogHelper.h"
#include "LogEvent.h"
#include "emsconfg.h"
#include "emstle.h"
#include "emstleconv.h"
#include "UniqueTimeProvider.h"
#include "ConfigManagerProxyClsid.h"
#include "HGTEphemerisXMLAdaptor.h"
#include "HGTOrbitExtMsgXMLAdaptor.h"
#include "SatConfig.h"

const ULONG c_ulTimeoutInterval	= 1000 * 5;	// every 5 seconds
const LONG c_lQuickCheckEphemerisPeriod = 2; // every two seconds

const ULONG c_ulGnssSubsystemId = 300;
const ULONG c_ulGnssConnectId = 10301;	// Connectivity component Id
const ULONG c_ulGnssTimeId    = 10302;	// Time Accuracy component Id
const ULONG c_ulGnssSatId     = 10303;	// Satellites component Id

const double m_dSecondsBeforeInitEphem = 7200.0; // 2 hours
const double c_dUnreasonableGPSTimeDifference = 31536000; // 1 year = 60 * 60 * 24 * 365
const double c_dSecondsBeforeReportGPSFailure = 3600.0; // 1 hour
const double c_dAllowedGPSTimeDifference = 300.0; // ie. 5 minutes
const double c_dClockResolution	= 0.012;	// min resolution in seconds

const unsigned long c_ulMaxPermissibleGnssError = 6;  // Will delay for 6 * 10 mins = 60mins

const CEMSSystemClock c_sysClock;

const char* COrbitManagerService::ms_szEphemerisMQTopicName = "ephemeris.xml";

void _JournalException( CEMSException &e );

#ifdef TRACE
#define LOG_TRACE(line) \
{ \
	TCHAR temp[16];  \
    _stprintf( temp, TEXT("%d"), line );    \
    CEMSLogHelper::LogTraceMsg( EMS_OM_TRACER, temp );  \
}
#else
#define LOG_TRACE(line)
#endif



COrbitManagerService::COrbitManagerService()
{
    m_hEventSignal = INVALID_HANDLE_VALUE;
	m_hEventStop = INVALID_HANDLE_VALUE;
    m_hTimerCheckClock = INVALID_HANDLE_VALUE;
	m_hTimerCheckEphemeris = INVALID_HANDLE_VALUE;

    m_pSinkOrbitRecords = NULL;
	m_pOrbitRecordsSrc = NULL;
    m_bShutdown = FALSE;
	m_gpsFirstSatellite = true;
	m_eGnssType = GNSS_UNKNOWN;
	m_lpGpsEphemeris = NULL;
	m_lpGpsClock = NULL;
	m_lpOrbit = NULL;
	m_lpSatInfo = NULL;
	m_pStatusBroadcast = NULL;

	m_hrFirstGPSError = EMS_OK;
	m_dSecondsBeforeReportGPSFailure = c_dSecondsBeforeReportGPSFailure;

	m_bOverrideGPSDate = FALSE;
	m_tleConsumer = NULL;
	m_pEphemConsumer = NULL;
	m_oTimeLastMCCUpdate.intTime = 0;

	m_ulGnssErrorCount = 0;
	m_pMccTleConsumer = NULL;
}

COrbitManagerService::~COrbitManagerService()
{
    _ReleaseServiceObjects();
	
}


EMS_RESULT 
COrbitManagerService::_Initialize()
{
    EMS_RESULT hr = EMS_OK;
	LARGE_INTEGER liDueTime;
	LONG lPeriod;

	m_ulGnssErrorCount = 0;

	_GetGNSS_Type( );

    InitCOMObjects();

    CEMSOrbitManagerConfig  *config = CEMSOrbitManagerConfig::GetConfig();
    m_ulLutID = config->GetLutID();
    m_fTimeZoneBias = config->GetTimeZoneBias();

	hr = _InitGNSS();

	if( EMS_OK != hr )
	{
		CEMSLogHelper::LogWarningMsg( EMS_OM_GNSS_INITIALIZATION_FAILED );
	}
	else
	{
		hr = m_gpsProcessTLE.Initialize( m_ulLutID, 
									 m_pOrbitRecordsSrc,
									 m_lpSatInfo, m_lpOrbit );
	}

	if ( EMS_OK == hr )
	{
		_RewriteOrbits();
	}

	if ( EMS_OK == hr )
	{
		_InitSecondsBeforeReportGPSAlarm();

		m_hEventStop   = CreateEvent( NULL, FALSE, FALSE, NULL );
		m_hEventSignal = CreateEvent( NULL, FALSE, FALSE, NULL );
		m_hTimerCheckClock     = CreateWaitableTimer( NULL, FALSE, NULL );
		m_hTimerCheckEphemeris = CreateWaitableTimer( NULL, FALSE, NULL );
	}

	if( (INVALID_HANDLE_VALUE == m_hEventStop) ||
		(INVALID_HANDLE_VALUE == m_hEventSignal) ||
		(INVALID_HANDLE_VALUE == m_hTimerCheckClock) || 
		(INVALID_HANDLE_VALUE == m_hTimerCheckEphemeris) )
	{
		hr = EMS_INVALID_HANDLE;
	}

    liDueTime.QuadPart = config->GetClockCheckTime() * -10000000;
    lPeriod = config->GetClockCheckTime() * 1000;

    SetWaitableTimer( m_hTimerCheckClock, &liDueTime, lPeriod, NULL, NULL, FALSE );

	m_dCheckEphemerisPeriod = config->GetClockCheckEpemeris();
	_SetCheckEphemerisTimer( false );

    config->Release();

	if ( EMS_OK == hr )
	{
		_Check_GNSSTime();
		_Check_GNSSEphemeris();
		_CheckOrbitsAge();
	}

	m_bOverrideGPSDate = _CheckForGPSDateOverride();
	
	{
		m_pMccTleConsumer = new MCCTLEConsumer( "tcp://localhost:61616?wireFormat=openwire&transport.keepAliveResponseRequired=true",
										 "MCCOrbits.txt",
										 2000, 
										 true );
		if( !m_pMccTleConsumer )
		{
			THROW_NOMEMORY_EXCEPTION();
		}

		// Start-up inbound MCC TLE consumer thread.
		Thread TPConsumerThread( m_pMccTleConsumer );
		TPConsumerThread.start();
		m_pMccTleConsumer->waitUntilReady();
		TPConsumerThread.join();
		if( !m_pMccTleConsumer->isConsumer() )
		{
			CEMSLogMsgParam param;
			param.Add( "MCC TLE Update" );
			CEMSLogHelper::LogMsg( EMSLogMsgInfo, EMS_TS_CONSUMER_NOT_CONNECTED, param );
		}
	}

	{
		m_tleConsumer = new TLEConsumer( "tcp://localhost:61616?wireFormat=openwire&transport.keepAliveResponseRequired=true",
										 "TLEUpdate.txt",
										 2000, 
										 true );
		if( !m_tleConsumer )
		{
			THROW_NOMEMORY_EXCEPTION();
		}

		// Start-up inbound Tracking Plan consumer thread.
		Thread TPConsumerThread( m_tleConsumer );
		TPConsumerThread.start();
		m_tleConsumer->waitUntilReady();
		TPConsumerThread.join();
		if( !m_tleConsumer->isConsumer() )
		{
			CEMSLogMsgParam param;
			param.Add( "TLE Update" );
			CEMSLogHelper::LogMsg( EMSLogMsgInfo, EMS_TS_CONSUMER_NOT_CONNECTED, param );
		}
	}
	
	{
		m_pEphemConsumer = new EphemConsumer( "tcp://localhost:61616?wireFormat=openwire&transport.keepAliveResponseRequired=true",
										      "EphemerisUpdate.xml",
										      2000, 
										      true );
		if( !m_pEphemConsumer )
		{
			THROW_NOMEMORY_EXCEPTION();
		}
		m_pEphemConsumer->SetTLEProcessor( &m_gpsProcessTLE );

		// Start-up inbound Tracking Plan consumer thread.
		Thread TPConsumerThread( m_pEphemConsumer );
		TPConsumerThread.start();
		m_pEphemConsumer->waitUntilReady();
		TPConsumerThread.join();
		if( !m_pEphemConsumer->isConsumer() )
		{
			CEMSLogMsgParam param;
			param.Add( "Ephemeris Update" );
			CEMSLogHelper::LogMsg( EMSLogMsgInfo, EMS_TS_CONSUMER_NOT_CONNECTED, param );
		}
	}

	



	return hr;
}


EMS_RESULT 
COrbitManagerService::_InitJavEphemData()
{
    EMS_RESULT hr = EMS_FALSE;

	if ( m_lpGpsEphemeris )	// IEMSJavGPSEphemeris implemented on Javad Interface
	{
		hr = m_JavGpsEphemeris.Open();
		if ( hr == EMS_OK )
		{
			hr = m_JavGpsEphemeris.InitEphemerisData();		
			

			m_oTimeNoEphemReceived.SetTime( c_sysClock.GetTime() );
		}
		else
		{
			_ReportStatus( 3 );
		}
		m_JavGpsEphemeris.Close();
	}

	return hr;
}


EMS_RESULT 
COrbitManagerService::_InitGNSS()
{
    EMS_RESULT hr = EMS_FALSE;

	if ( m_eGnssType == GNSS_SYMMETRICOM )
	{
		hr = m_SymGpsEphemeris.Initialize( m_lpSatInfo, m_lpOrbit, 
										   reinterpret_cast<IEMSGpsEphemeris*>(m_lpGpsEphemeris) );
		if ( EMS_OK == hr )
			hr = m_SymGpsEphemeris.SetSatellites( );
	}
	else if ( m_eGnssType == GNSS_JAVAD )
	{
		hr = m_JavGpsEphemeris.Initialize( m_lpSatInfo, m_lpOrbit,
										   reinterpret_cast<IEMSJavadInterface*>(m_lpGpsEphemeris) );
		if ( hr == EMS_OK )
			hr = _InitJavEphemData();

		if ( hr == EMS_OK )
			hr = m_JavGpsEphemeris.SetSatellites( );

		if ( hr == EMS_OK )
			hr = m_JavGpsEphemeris.SetGalSatellites( );

		if ( hr == EMS_OK )
			hr = m_JavGpsEphemeris.SetGloSatellites( );
	}

	return hr;
}


void COrbitManagerService::InitCOMObjects( )
{
	EMS_RESULT hr = EMS_OK;

	// previously initialized logging
	// Assume that this has been done by the service so don't repeat

	if ( !m_lpOrbit )
	{
		hr = CoCreateInstance( CLSID_EMSOrbit, 0, CLSCTX_ALL, 
										IID_IEMSOrbit, (LPVOID*)&m_lpOrbit);

		if ( EMS_OK != hr )
			m_lpOrbit = 0;
	}

	if ( !m_lpSatInfo )
	{
		if( CCBootstrap::IsMEOSystem() )
		{
			hr = CoCreateInstance( CLSID_EMSConfigProxy, 0, CLSCTX_ALL, 
									IID_IEMSSatelliteInfo, (LPVOID*)&m_lpSatInfo );
		}
		else
		{
			hr = CoCreateInstance( CLSID_EMSSatelliteInfo, 0, CLSCTX_ALL, IID_IEMSSatelliteInfo6, 
									(LPVOID*)&m_lpSatInfo );
		}

		if ( EMS_OK != hr )
			m_lpSatInfo = 0;
	}

	if ( m_eGnssType == GNSS_SYMMETRICOM )
	{
		if ( !m_lpGpsClock )
		{
			hr = CoCreateInstance( CLSID_EMSGpsClock, 0, CLSCTX_ALL, 
											IID_IEMSGpsClock, (LPVOID*)&m_lpGpsClock );

			if ( ( EMS_OK == hr ) && m_lpGpsClock )
			{
				hr = m_lpGpsClock->QueryInterface( IID_IEMSGpsEphemeris, 
								(LPVOID*)&m_lpGpsEphemeris );

				if ( EMS_OK != hr )
					m_lpGpsEphemeris = 0;
			}
			else
				m_lpGpsClock = 0;
		}
	}
	else if ( m_eGnssType == GNSS_JAVAD )
	{
		if ( !m_lpGpsEphemeris )
		{
			hr = CoCreateInstance( CLSID_EMSJavadInterface, 0, CLSCTX_ALL,
								   IID_IEMSJavadInterface, (LPVOID*)&m_lpGpsEphemeris);
			if ( EMS_OK != hr )
				m_lpGpsEphemeris = 0;
		}
	}

	if ( !m_pStatusBroadcast )
	{

		EMS_RESULT hr = CoCreateInstance( CLSID_EMSStatusBroadcaster, NULL, CLSCTX_ALL, 
								IID_IEMSStatusBroadcaster, (void**) &m_pStatusBroadcast );

		if ( EMS_OK != hr )
		{
			m_pStatusBroadcast = NULL;
		}
	}

	_OpenSinks();
	_OpenSources();
    _OpenLogger();

    return;
}


void COrbitManagerService::ReleaseCOMObjects()
{
	if( m_pStatusBroadcast )
	{
		m_pStatusBroadcast->Release();
		m_pStatusBroadcast = NULL;
	}

	if ( m_eGnssType == GNSS_SYMMETRICOM )
	{
		if ( m_lpGpsClock )
		{
			m_lpGpsClock->Release( );
			m_lpGpsClock = 0;
		}

		if ( m_lpGpsEphemeris )
		{
			reinterpret_cast<IEMSGpsEphemeris*>(m_lpGpsEphemeris)->Release();
			m_lpGpsEphemeris = 0;
		}
	}
	else if ( m_eGnssType == GNSS_JAVAD )
	{
		if ( m_lpGpsEphemeris )
		{
			reinterpret_cast<IEMSJavadInterface*>(m_lpGpsEphemeris)->Release();
			m_lpGpsEphemeris = 0;
		}
	}

	if( m_lpOrbit ) 
	{
		m_lpOrbit->Release();
		m_lpOrbit = NULL;
	}

	if( m_lpSatInfo )
	{
		m_lpSatInfo->Release();
		m_lpSatInfo = NULL;
	}



	_CloseSinks();
	_CloseSources();
	CEMSLogHelper::Reset();

    return;
}


EMS_RESULT COrbitManagerService::_SetCheckEphemerisTimer( bool bQuick )
{
	EMS_RESULT hr = EMS_OK;

	if ( INVALID_HANDLE_VALUE != m_hTimerCheckEphemeris )
	{
		CancelWaitableTimer( m_hTimerCheckEphemeris );

		LARGE_INTEGER liDueTime;
		LONG lPeriod = (bQuick) ? c_lQuickCheckEphemerisPeriod : (LONG)m_dCheckEphemerisPeriod;

		liDueTime.QuadPart = lPeriod;

		liDueTime.QuadPart *= -10000000;	// 100 nanoseconds (relative)

		lPeriod *= 1000;					// milliseconds

		SetWaitableTimer( m_hTimerCheckEphemeris, &liDueTime, lPeriod, NULL, NULL, FALSE );
	}
	else
		hr = EMS_INVALID_HANDLE;

	return hr;
}


void COrbitManagerService::_ReleaseServiceObjects()
{
	if ( (m_hEventStop != INVALID_HANDLE_VALUE) || (NULL != m_hEventStop) )
	{
		CloseHandle( m_hEventStop );
		m_hEventStop = INVALID_HANDLE_VALUE;
	}

	if ( (m_hEventSignal != INVALID_HANDLE_VALUE) || (NULL != m_hEventSignal) )
	{
		CloseHandle( m_hEventSignal );
		m_hEventSignal = INVALID_HANDLE_VALUE;
	}

	if ( (m_hTimerCheckClock != INVALID_HANDLE_VALUE) || (NULL != m_hTimerCheckClock) )
	{
		CloseHandle( m_hTimerCheckClock );
		m_hTimerCheckClock = INVALID_HANDLE_VALUE;
	}

	if ( (m_hTimerCheckEphemeris != INVALID_HANDLE_VALUE) || (NULL != m_hTimerCheckEphemeris ) )
	{
		CloseHandle( m_hTimerCheckEphemeris );
		m_hTimerCheckEphemeris = INVALID_HANDLE_VALUE;
	}

    ReleaseCOMObjects();
}


int COrbitManagerService::StopIsEMSAccepted()
{
    return TRUE;
}


long COrbitManagerService::RemoveEMSService()
{
    EMS_RESULT hr = CEMSService::RemoveEMSService();
	return hr;
}


long COrbitManagerService::InstallEMSService()
{
	EMS_RESULT hr = EMS_OK;

	if ( IsService() )
	{
		hr = CEMSService::InstallEMSService();
	}

	return hr;
}


long COrbitManagerService::ContinueEMSService()
{
	if ( m_bPaused )
	{
		m_bPaused = FALSE;

		SetEvent( m_hEventSignal );
	}
	return EMS_OK;
}


long COrbitManagerService::PauseEMSService()
{
	if ( !m_bPaused )
	{
		m_bPaused = TRUE;

		SetEvent( m_hEventSignal );
	}
	return EMS_OK; 
}


long COrbitManagerService::StopEMSService()
{
	ReportServiceStatus( EMS_SERVICE_STOP_PENDING );

	SetEvent( m_hEventStop );

	return EMS_OK; 
}


long COrbitManagerService::StartEMSService(unsigned long,char * *)
{
    EMS_RESULT hr;

    ReportServiceStatus( EMS_SERVICE_RUNNING );

	try
	{
		hr = _Initialize();
	}
	catch( CEMSException &e )
	{
		_JournalException( e );
		hr = e.GetErrCode();
	}

    if ( hr == EMS_OK )
    {
        hr = _ServiceProcessLoop();
    }

	if( m_pEphemConsumer )
	{
		delete m_pEphemConsumer;
		m_pEphemConsumer = NULL;
	}

	if( m_tleConsumer )
	{
		delete m_tleConsumer;
		m_tleConsumer = NULL;
	}

	m_gpsProcessTLE.Reset( );
    _ReleaseServiceObjects();

    return hr;
}


EMS_RESULT COrbitManagerService::_ServiceProcessLoop()
{
    EMS_RESULT hr = EMS_OK;

	CEMSLogHelper::LogInfoMsg( EMS_OM_SERVICE_START );

    m_hEvent[ 0 ] = m_hEventStop;
    m_hEvent[ 1 ] = m_hEventSignal;
    m_hEvent[ 2 ] = m_hTimerCheckClock;
	m_hEvent[ 3 ] = ( m_pSinkOrbitRecords ) ? m_pSinkOrbitRecords->GetEventHandle() : 0;
	m_hEvent[ 4 ] = m_hTimerCheckEphemeris;

    m_dwHandleCount = 5;

    while( TRUE != m_bShutdown )
    {
        DWORD dwResult = WaitForMultipleObjects( m_dwHandleCount, m_hEvent, FALSE, c_ulTimeoutInterval );

        switch( dwResult )
        {
        case WAIT_OBJECT_0:     // asked to stop 
            LOG_TRACE(__LINE__);
            ReportServiceStatus( EMS_SERVICE_STOP_PENDING );
            m_bShutdown = TRUE;
            CancelWaitableTimer( m_hTimerCheckClock );
			CancelWaitableTimer( m_hTimerCheckEphemeris );
            break;

        case WAIT_OBJECT_0 + 1:
            ReportServiceStatus( EMS_SERVICE_RUNNING );
            break;

        case WAIT_OBJECT_0 + 2:
            LOG_TRACE(__LINE__);
            _CheckTimeZone();
			_Check_GNSSTime();
		    ReportServiceStatus( EMS_SERVICE_RUNNING );
            break;

        case WAIT_OBJECT_0 + 3:
            hr = _ProcessRcvdOrbit();
            ReportServiceStatus( EMS_SERVICE_RUNNING );
            break;

		case WAIT_OBJECT_0 + 4: // check ephemeris
			_Check_GNSSEphemeris();
			_CheckOrbitsAge();
			_Check_TimeAccuracy();
			ReportServiceStatus( EMS_SERVICE_RUNNING );
			break;

        case WAIT_TIMEOUT:
            LOG_TRACE(__LINE__);
			_OutputQueuedEphemeris();
			_OutputOrbitsToMCC();
            ReportServiceStatus( EMS_SERVICE_RUNNING );
            break;

        default:
            break;
        }
    }

	CEMSLogHelper::LogInfoMsg( EMS_OM_SERVICE_STOP );
    LOG_TRACE(__LINE__);

    return hr;
}


void 
COrbitManagerService::_OpenSinks()
{
	IEMSDataPipeline* pPipe = NULL;

	try
	{
		if( !m_pSinkOrbitRecords )
		{
			m_pSinkOrbitRecords = new CEMSPacketSink( MEO_OMGR_TLE_DATA, sizeof(EMSTLERECORD) );

			if( !m_pSinkOrbitRecords )
			{
				THROW_NOMEMORY_EXCEPTION();
			}
			EMS_RESULT hr = m_pSinkOrbitRecords->SetReceivingProcessID( EMSLOGCAT_OrbitManager );
			if ( !SUCCEEDED(hr) ) THROW_RUNTIME_EXCEPTION(hr);


			hr = CoCreateInstance( CLSID_EMSDataPipeline, NULL, CLSCTX_ALL, 
									IID_IEMSDataPipeline, (void**) &pPipe );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			if( !pPipe )
			{
				THROW_NULL_POINTER_EXCEPTION();
			}

			hr = pPipe->RegisterSink( m_pSinkOrbitRecords );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			pPipe->Release();
			pPipe = NULL;
		}
	}
	catch( ... )
	{
		if( pPipe )
		{
			pPipe->Release();
			pPipe = NULL;
		}

		if( m_pSinkOrbitRecords )
		{
			m_pSinkOrbitRecords->Release();
			m_pSinkOrbitRecords = NULL;
		}

		throw;
	}
}

void 
COrbitManagerService::_CloseSinks()
{
	IEMSDataPipeline* pPipe = NULL;

	try
	{
		if( m_pSinkOrbitRecords )
		{

			EMS_RESULT hr = CoCreateInstance( CLSID_EMSDataPipeline, NULL, CLSCTX_ALL, 
											  IID_IEMSDataPipeline, (void**) &pPipe );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			if( !pPipe )
			{
				THROW_NULL_POINTER_EXCEPTION();
			}

			hr = pPipe->UnRegisterSink( m_pSinkOrbitRecords );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			pPipe->Release();
			pPipe = NULL;

			m_pSinkOrbitRecords->Release();
			m_pSinkOrbitRecords = NULL;

		}
	}
	catch( ... )
	{
		if( pPipe )
		{
			pPipe->Release();
			pPipe = NULL;
		}

		if( m_pSinkOrbitRecords )
		{
			m_pSinkOrbitRecords->Release();
			m_pSinkOrbitRecords = NULL;
		}

		throw;
	}
}


void 
COrbitManagerService::_OpenSources()
{
	IEMSDataPipeline* pPipe = NULL;

	try
	{
		if( !m_pOrbitRecordsSrc )
		{
			m_pOrbitRecordsSrc = new CEMSPacketSource( LEO_TLE_DATA, sizeof(EMSTLERECORD) );

			if( !m_pOrbitRecordsSrc )
			{
				THROW_NOMEMORY_EXCEPTION();
			}

			EMS_RESULT hr = CoCreateInstance( CLSID_EMSDataPipeline, NULL, CLSCTX_ALL, 
											  IID_IEMSDataPipeline, (void**) &pPipe );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			if( !pPipe )
			{
				THROW_NULL_POINTER_EXCEPTION();
			}

			hr = pPipe->RegisterSource( m_pOrbitRecordsSrc );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			pPipe->Release();
			pPipe = NULL;
		}
	}
	catch( ... )
	{
		if( pPipe )
		{
			pPipe->Release();
			pPipe = NULL;
		}

		if( m_pOrbitRecordsSrc )
		{
			m_pOrbitRecordsSrc->Release();
			m_pOrbitRecordsSrc = NULL;
		}

		throw;
	}
}


void 
COrbitManagerService::_CloseSources()
{
	IEMSDataPipeline* pPipe = NULL;

	try
	{
		if( m_pOrbitRecordsSrc )
		{

			EMS_RESULT hr = CoCreateInstance( CLSID_EMSDataPipeline, NULL, CLSCTX_ALL, 
											  IID_IEMSDataPipeline, (void**) &pPipe );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			if( !pPipe )
			{
				THROW_NULL_POINTER_EXCEPTION();
			}

			hr = pPipe->UnRegisterSource( m_pOrbitRecordsSrc );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			pPipe->Release();
			pPipe = NULL;

			m_pOrbitRecordsSrc->Release();
			m_pOrbitRecordsSrc = NULL;

		}
	}
	catch( ... )
	{
		if( pPipe )
		{
			pPipe->Release();
			pPipe = NULL;
		}

		if( m_pOrbitRecordsSrc )
		{
			m_pOrbitRecordsSrc->Release();
			m_pOrbitRecordsSrc = NULL;
		}

		throw;
	}
}


EMS_RESULT COrbitManagerService::_ProcessRcvdOrbit()
{
    EMS_RESULT		hr;
	EMSTLERECORD	tleRecord;
    ULONG			ulBytesRead;
	bool			bDone = false;

	if( !m_pSinkOrbitRecords )
	{
		THROW_NULL_POINTER_EXCEPTION();
	}

	// There's orbit data on the pipeline. Get it, validate it and send it.
	memset( &tleRecord, 0, sizeof(EMSTLERECORD) );

    while ( !bDone  && 
		    EMS_OK == m_pSinkOrbitRecords->Read( (BYTE*)&tleRecord, 
												sizeof(EMSTLERECORD), 
												&ulBytesRead ) )
	{
		if ( 0 == ulBytesRead )
		{
			bDone = true;
		}
		else
		{
			Sleep( 100 );

			hr = m_gpsProcessTLE.SetNewTLE( &tleRecord, EMSSCC_ValidateInstall );
			memset( &tleRecord, 0, sizeof(EMSTLERECORD) );
		}
    }
    return hr;
}


EMS_RESULT COrbitManagerService::_RewriteOrbits( )
{
	ULONG			ulSatId;
	EMSTIME			timeEpoch;
	EMS_RESULT		hr = EMS_OK;

	try
	{
		if ( m_lpSatInfo )
		{
			ULONG ulNoradId = 0;

			for ( ulSatId = 1; ulSatId <= c_nMaxGloSatID; ulSatId++ )
			{
				hr = m_lpSatInfo->GetNoradID( ulSatId, &ulNoradId );
			
				if ( ( EMS_OK == hr ) && ulNoradId )
				{
					hr = m_gpsProcessTLE.RewriteOrbit( ulSatId, ulNoradId, &timeEpoch );
					if ( EMS_OK == hr )
					{
						// Was successful, so log it
						CEMSLogMsgParam	paramInfo(3);

						paramInfo.Add( ulSatId );
						paramInfo.Add( ulNoradId );
						paramInfo.AddString( CEMSConversionUtil::ConvertToDateTimeHiResStringW( timeEpoch ).c_str() );
						CEMSLogHelper::LogInfoMsg( EMS_OM_ORBIT_LOADED, paramInfo );
					}
					else
					{
						// Not loaded, so raise a warning
						CEMSLogMsgParam	paramWarn(2);

						paramWarn.Add( ulSatId );
						paramWarn.Add( ulNoradId );
						CEMSLogHelper::LogWarningMsg( EMS_OM_ORBIT_NOT_LOADED, paramWarn );
					}
				}
			}
		}
		else
			hr = EMS_NO_SATINFO_OBJ;
	}

	catch (...)
	{
		hr = EMS_EXCEPTION;
	}
	return hr;
}


EMS_RESULT COrbitManagerService::_CheckOrbitsAge()
{
	EMS_RESULT	hr = EMS_OK;
	ULONG		ulSatId;
	bool		bFoundOldOrbit;
	char		sSat[4];
	char		sSatList[256];
	CEMSLogMsgParam	param;

	try
	{
		bFoundOldOrbit = false;
		memset( sSatList, 0, sizeof(sSatList) );

		if ( m_lpSatInfo )
		{
			ULONG ulNoradId = 0;

			for ( ulSatId = 1; ulSatId <= c_nMaxGloSatID; ulSatId++ )
			{
				hr = m_lpSatInfo->GetNoradID( ulSatId, &ulNoradId );
			
				if ( ( EMS_OK == hr ) && ulNoradId )
				{
					if ( EMS_FALSE == m_gpsProcessTLE.IsTLECurrent( ulSatId ) )
					{
						sprintf( sSat, "%3.3u ", ulSatId );
						strcat( sSatList, sSat );
						bFoundOldOrbit = true;
					}
				}
			}

			if ( bFoundOldOrbit == true )
			{
				// raise a warning message
				param.Add( sSatList );
				CEMSLogHelper::LogWarningMsg( EMS_OM_ORBIT_NOT_CURRENT, param );
			}
		}
		else
			hr = EMS_NO_SATINFO_OBJ;
	}

	catch (...)
	{
		hr = EMS_EXCEPTION;
	}

	return hr;
}


void 
COrbitManagerService::_CheckTimeZone()
{
    BOOL bResetTZ = FALSE;
    TIME_ZONE_INFORMATION tz;
    DWORD dwTemp = GetTimeZoneInformation( &tz );

    if( TIME_ZONE_ID_UNKNOWN != dwTemp )
        bResetTZ = TRUE;
    else if( tz.Bias != (int)m_fTimeZoneBias )
        bResetTZ = TRUE;

    if( TRUE == bResetTZ )
    {
        memset( &tz, 0, sizeof(TIME_ZONE_INFORMATION) );
        tz.Bias = (int)m_fTimeZoneBias;
        SetTimeZoneInformation( &tz );
    }
}


void COrbitManagerService::_Check_GNSSEphemeris()
{
	bool bMore;
	
	if ( m_eGnssType == GNSS_SYMMETRICOM )
	{
		bMore = _CheckSymEphemeris( );
		_SetCheckEphemerisTimer( true == bMore );
	}
	else if ( m_eGnssType == GNSS_JAVAD )
	{
		_CheckJavEphemeris();
	}
}


bool COrbitManagerService::_CheckSymEphemeris( )
{
	EMS_RESULT	hr = EMS_OK;
	bool		bMore = false;

	if ( m_lpGpsEphemeris )	// IEMSGPSEphemeris implemented on GPS Clock
	{
		EMSTLERECORD tleRecord;
		memset( &tleRecord, 0, sizeof(tleRecord));
		EMSEPHEMERISDATA2 ephemRec;
		memset( &ephemRec, 0, sizeof(ephemRec));

		ephemRec.constellation = EMS_CONSTELLATION_DASS;

		if ( m_gpsFirstSatellite )
			hr = m_SymGpsEphemeris.GetFirstTLE( &tleRecord, &ephemRec, &bMore );
		else
			hr = m_SymGpsEphemeris.GetNextTLE( &tleRecord, &ephemRec, &bMore );

		if ( EMS_OK == hr )
		{
			hr = m_gpsProcessTLE.SetNewTLE( &tleRecord, EMSSCC_ValidateInstall );

			if( EMS_OK == hr )
			{
				EMSSCALEDEPHEMERISDATAEX ephemScaled;
				memset( &ephemScaled, 0, sizeof(ephemScaled));

				ephemScaled.ulSatID = ephemRec.ulSatID;
				ephemScaled.constellation = ephemRec.constellation;

				hr = CEMSTLEConvert::ScaleEphemerisData( ephemRec.baseData, ephemScaled.baseData );

				if( EMS_OK == hr )
					_QueueEphemeris( ephemScaled );
			}

		}

		m_gpsFirstSatellite = ( false == bMore );
	}
	return bMore;
}


EMS_RESULT
COrbitManagerService::_CheckJavEphemeris()
{
    EMS_RESULT	hr = EMS_FALSE;
	ULONG		ulNbConnFailure = 0;

	m_wszGNSSSatMsg = L"";
	if ( m_lpGpsEphemeris )	// IEMSJavGPSEphemeris implemented on Javad Interface
	{
		// GPS
		hr = m_JavGpsEphemeris.Open();
		if ( hr == EMS_OK )
		{
			if ( m_JavGpsEphemeris.InitGpsEphemeris() == EMS_OK )
			{
				Sleep( 3000 ); // Wait 3 seconds to give enough time to Javad receiver
				hr = _CheckJavGpsEphemeris();

				if ( (hr == EMS_ERR_GPS_SYSTEM) || (hr == EMS_ERR_GPS_INVALID_EPHEMERIS) )
				{
					m_wszGNSSSatMsg += L"Getting GPS satellite data from GNSS failed.";
				}
			}
		}
		else
		{
			ulNbConnFailure++;
			m_wszGNSSSatMsg += L"Could not connect to GNSS to get GPS satellite data. ";
		}
		m_JavGpsEphemeris.Close();

		// Galileo
		hr = m_JavGpsEphemeris.Open();
		if ( hr == EMS_OK )
		{
			if ( m_JavGpsEphemeris.InitGalEphemeris() == EMS_OK )
			{
				Sleep( 3000 ); // Wait 3 seconds to give enough time to Javad receiver
				hr = _CheckJavGalEphemeris();

				if ( (hr == EMS_ERR_GPS_SYSTEM) || (hr == EMS_ERR_GPS_INVALID_EPHEMERIS) )
				{
					m_wszGNSSSatMsg += L"Getting Galileo satellite data from GNSS failed.";
				}
			}
		}
		else
		{
			ulNbConnFailure++;
			m_wszGNSSSatMsg += L"Could not connect to GNSS to get Galileo satellite data. ";
		}
		m_JavGpsEphemeris.Close();

		// Glonass
		hr = m_JavGpsEphemeris.Open();
		if ( hr == EMS_OK )
		{
			if ( m_JavGpsEphemeris.InitGloEphemeris() == EMS_OK )
			{
				Sleep( 3000 ); // Wait 3 seconds to give enough time to Javad receiver
				hr = _CheckJavGloEphemeris();

				if ( (hr == EMS_ERR_GPS_SYSTEM) || (hr == EMS_ERR_GPS_INVALID_EPHEMERIS) )
				{
					m_wszGNSSSatMsg += L"Getting Glonass satellite data from GNSS failed.";
				}
			}
		}
		else
		{
			ulNbConnFailure++;
			m_wszGNSSSatMsg += L"Could not connect to GNSS to get Glonass satellite data.";
		}
		m_JavGpsEphemeris.Close();
	}

	_ReportStatus( ulNbConnFailure );

	return hr;
}


EMS_RESULT COrbitManagerService::_CheckJavGpsEphemeris( )
{
	EMS_RESULT	hr = EMS_OK;
	ULONG		i, ulNumRec = 0;
	wstring		wszSatId = L"";

	try
	{
		EMSTLERECORD tleRecords[32];
		memset( tleRecords, 0, sizeof(tleRecords));
		EMSEPHEMERISDATA2 ephemRecs[32];
		memset( ephemRecs, 0, sizeof(ephemRecs));


		hr = m_JavGpsEphemeris.GetGpsTLERecords( &ulNumRec, tleRecords, ephemRecs );



		if ( ulNumRec > 0 )
		{
			m_oTimeNoEphemReceived.SetTime( c_sysClock.GetTime() );
		}

		if ( hr == EMS_OK )
		{
			for ( i=0; i<ulNumRec; i++ )
			{
				// Check for any unhealthy satellite
				if ( ephemRecs[i].baseData.cSVHealth & 0x20 )
				{
					wszSatId += CEMSConversionUtil::ConvertToString( ephemRecs[i].ulSatID );
					wszSatId += L" ";
				}
				//SIS
				tleRecords[i].fCoVarMatrix[0] = SIS;	//refer EMSProcessTLEMEO.h for valid values
				hr = m_gpsProcessTLE.SetNewTLE( &tleRecords[i], EMSSCC_ValidateInstall );

				if( EMS_OK == hr )
				{
					EMSSCALEDEPHEMERISDATAEX ephemScaled;
					memset( &ephemScaled, 0, sizeof(ephemScaled));

					ephemScaled.ulSatID = ephemRecs[i].ulSatID;
					ephemScaled.constellation = ephemRecs[i].constellation;

					hr = CEMSTLEConvert::ScaleEphemerisData( ephemRecs[i].baseData, ephemScaled.baseData );

					if( EMS_OK == hr )
						_QueueEphemeris( ephemScaled );
					
				}

			}
			if ( !(wszSatId.empty()) )
			{
				m_wszGNSSSatMsg += L"Unhealthy GPS satellites: ";
				m_wszGNSSSatMsg += wszSatId;
			}
		}
		
	}
	catch ( ... )
	{
		CEMSLogMsgParam	param;
		param.Add( hr );
		CEMSLogHelper::LogInfoMsg( EMS_OM_EXCEPTION, param );
		throw;
	}

	return hr;
}


EMS_RESULT COrbitManagerService::_CheckJavGalEphemeris( )
{
	EMS_RESULT	hr = EMS_OK;
	ULONG		i, ulNumRec = 0;
	wstring		wszSatId = L"";

	try
	{
		EMSTLERECORD tleRecords[30];
		memset( tleRecords, 0, sizeof(tleRecords));
		EMSEPHEMERISDATA2 ephemRecs[30];
		memset( ephemRecs, 0, sizeof(ephemRecs));

		hr = m_JavGpsEphemeris.GetGalTLERecords( &ulNumRec, tleRecords, ephemRecs );

		if ( ulNumRec > 0 )
		{
			m_oTimeNoEphemReceived.SetTime( c_sysClock.GetTime() );
		}

		if ( hr == EMS_OK )
		{
			for ( i=0; i<ulNumRec; i++ )
			{
				// Check for any unhealthy satellite
				if ( ephemRecs[i].baseData.cSVHealth & 0x20 )
				{
					wszSatId += CEMSConversionUtil::ConvertToString( ephemRecs[i].ulSatID );
					wszSatId += L" ";
				}
				tleRecords[i].fCoVarMatrix[0] = SIS;	//refer EMSProcessTLEMEO.h for valid values

				hr = m_gpsProcessTLE.SetNewTLE( &tleRecords[i], EMSSCC_ValidateInstall );

				if( EMS_OK == hr )
				{
					EMSSCALEDEPHEMERISDATAEX ephemScaled;
					memset( &ephemScaled, 0, sizeof(ephemScaled));

					ephemScaled.ulSatID = ephemRecs[i].ulSatID;
					ephemScaled.constellation = ephemRecs[i].constellation;

					hr = CEMSTLEConvert::ScaleEphemerisData( ephemRecs[i].baseData, ephemScaled.baseData );

					if( EMS_OK == hr )
						_QueueEphemeris( ephemScaled );
				}
			}

			if ( !(wszSatId.empty()) )
			{
				m_wszGNSSSatMsg += L"Unhealthy Galileo satellite(s): ";
				m_wszGNSSSatMsg += wszSatId;
			}
		}

	}
	catch ( ... )
	{
		CEMSLogMsgParam	param;
		param.Add( hr );
		CEMSLogHelper::LogInfoMsg( EMS_OM_EXCEPTION, param );
	}

	return hr;
}


EMS_RESULT COrbitManagerService::_CheckJavGloEphemeris( )
{
	EMS_RESULT	hr = EMS_OK;
	ULONG		i, ulNumRec = 0;
	wstring		wszSatId = L"";

	try
	{
		EMSTLERECORD tleRecords[24];
		EMSGLOEPHEMERIS2 ephemRecs[24];
		memset( ephemRecs, 0, sizeof(ephemRecs));


		hr = m_JavGpsEphemeris.GetGloTLERecords( &ulNumRec, tleRecords, ephemRecs );

		if ( ulNumRec > 0 )
		{
			m_oTimeNoEphemReceived.SetTime( c_sysClock.GetTime() );
		}

		if ( hr == EMS_OK )
		{
			for ( i=0; i<ulNumRec; i++ )
			{
				// Check for any unhealthy satellite
				if ( ephemRecs[i].baseData.cHealth & 0x01 )
				{
					wszSatId += CEMSConversionUtil::ConvertToString( ephemRecs[i].ulSatID );
					wszSatId += L" ";
				}
				tleRecords[i].fCoVarMatrix[0] = SIS;	//refer EMSProcessTLEMEO.h for valid values
				hr = m_gpsProcessTLE.SetNewTLE( &tleRecords[i], EMSSCC_ValidateInstall );
			}

			if ( !(wszSatId.empty()) )
			{
				m_wszGNSSSatMsg += L" Unhealthy Glonass satellite(s): ";
				m_wszGNSSSatMsg += wszSatId;
			}
		}
	}
	catch ( ... )
	{
		CEMSLogMsgParam	param;
		param.Add( hr );
		CEMSLogHelper::LogInfoMsg( EMS_OM_EXCEPTION, param );
		throw;
	}

	return hr;
}


void COrbitManagerService::_Check_TimeAccuracy()
{
	EMS_RESULT	hr = EMS_OK;
	float		fAccuracy;

	if ( m_eGnssType == GNSS_JAVAD )
	{
		if ( m_lpGpsEphemeris )	// IEMSJavGPSEphemeris implemented on Javad Interface
		{
			hr = m_JavGpsEphemeris.Open();
			if ( hr == EMS_OK )
			{
				hr = m_JavGpsEphemeris.GetTimeAccuracy( &fAccuracy );
				if ( hr == EMS_OK )
				{
					m_ulGnssErrorCount = 0;

					if ( fAccuracy < 10e-3 )
					{
						_UpdateGNSSStatus( c_ulGnssTimeId, EMS_STATUS_OK, L"Time Accuracy",
											L"The GNSS receiver clock is properly synchronized." );
					}
					else
					{
						_UpdateGNSSStatus( c_ulGnssTimeId, EMS_STATUS_ERROR, L"Time Accuracy",
											L"The GNSS receiver clock is not properly synchronized." );
					}
				}
				else
				{

					if(m_ulGnssErrorCount < c_ulMaxPermissibleGnssError)
						_UpdateGNSSStatus( c_ulGnssTimeId, EMS_STATUS_OK, L"Time Accuracy",
													L"Got the GNSS Receiver time accuracy." );
					else
						_UpdateGNSSStatus( c_ulGnssTimeId, EMS_STATUS_WARNING, L"Time Accuracy",
											L"Could not get the GNSS Receiver time accuracy." );

					m_ulGnssErrorCount++;
				}
			}
			else
			{
				_UpdateGNSSStatus( c_ulGnssTimeId, EMS_STATUS_WARNING, L"Time Accuracy",
									L"Could not connect to GNSS Receiver to check time accuracy." );
			}
			m_JavGpsEphemeris.Close();
		}
	}
}


void COrbitManagerService::_Check_GNSSTime()
{
	if ( m_eGnssType == GNSS_SYMMETRICOM )
		_CheckSymTime();
	else if ( m_eGnssType == GNSS_JAVAD )
		_CheckJavTime();
}


void COrbitManagerService::_CheckJavTime()
{
	EMS_RESULT	hr = EMS_OK;
	EMSTIME		timeGPS;

	if ( m_lpGpsEphemeris )	// IEMSJavGPSEphemeris implemented on Javad Interface
	{
		hr = m_JavGpsEphemeris.Open();
		if ( hr == EMS_OK )
		{
			hr = m_JavGpsEphemeris.GetTime( &timeGPS );
			if ( hr == EMS_OK )
			{
				TCHAR szInfo[64];
				CEMSTime timeTemp( c_sysClock.GetTime() );
				double dSecsDiff = fabs( timeTemp.SecondsDifferent( timeGPS ) );

/*				if ( dSecsDiff < m_dAllowedGPSTimeDifference )
				{
					if ( dSecsDiff > 2*c_dClockResolution )
					{
						hr = m_JavGpsEphemeris.SyncSystemClock( );

						if ( hr == EMS_OK )
						{
							_stprintf( szInfo, TEXT("%.6lf"), timeTemp.SecondsDifferent( timeGPS ) );

							CEMSLogHelper::LogInfoMsg( EMS_MAST_GPSCLOCK_CHANGE, szInfo );
						}
					}
				}
				else if ( dSecsDiff < m_dUnreasonableGPSTimeDifference )
				{
					_stprintf( szInfo, TEXT("%.6lf"), dSecsDiff );

					CEMSLogHelper::LogAlarmMsg( EMS_MAST_GPSCLOCK_DIFF, szInfo );
				}
*/
				if ( (dSecsDiff > 1) && (dSecsDiff < m_dUnreasonableGPSTimeDifference) )
				{
					_stprintf( szInfo, TEXT("%.6lf"), dSecsDiff );

					CEMSLogHelper::LogAlarmMsg( EMS_MAST_GPSCLOCK_DIFF, szInfo );
				}
			}
		}
		_UpdateTimeGPSError( hr );
		m_JavGpsEphemeris.Close();
	}
}


void COrbitManagerService::_CheckSymTime()
{
	EMS_RESULT hr = EMS_OK;

	if ( m_lpGpsClock )
	{
		hr = m_lpGpsClock->Open( GPS_CLOCK_DEVICE_0 );

		if ( hr == EMS_OK )
		{
			DWORD dwMode = 0;

			if ( m_lpGpsClock->GetMode( &dwMode ) == EMS_OK )
			{
				EMSTIME timeGPS;

				if ( ( dwMode & GPS_CLOCK_MODE_GPS ) != GPS_CLOCK_MODE_GPS )
				{
					hr = m_lpGpsClock->SetMode( GPS_CLOCK_MODE_GPS );
				}

				if ( hr == EMS_OK )
				{
					hr = m_lpGpsClock->ReadTime( &timeGPS );
				}

				if ( hr == EMS_OK )
				{
					TCHAR szInfo[64];
					CEMSTime timeTemp( c_sysClock.GetTime() );
					double dSecsDiff = fabs( timeTemp.SecondsDifferent( timeGPS ) );

					if ( dSecsDiff < m_dAllowedGPSTimeDifference )
					{
						if ( dSecsDiff > 2*c_dClockResolution )
						{
							hr = m_lpGpsClock->SyncSystemClock( );

							if ( hr == EMS_OK )
							{
								_stprintf( szInfo, TEXT("%.6lf"), timeTemp.SecondsDifferent( timeGPS ) );

								CEMSLogHelper::LogInfoMsg( EMS_MAST_GPSCLOCK_CHANGE, szInfo );
							}
						}
					}
					else
					{
						// Ticket 97394:  Early versions of Symmetricom GPS clocks have faulty firmware
						// where the date is wrong, but the time is correct.  If the flag has been set
						// indicating this system has that version of card, override the GPS date with the
						// system clock date if the year, month or day disagree.
						if( m_bOverrideGPSDate )
						{
							_DoGPSSynchWithDateOverride( timeGPS );
							
						}
						else if ( dSecsDiff < m_dUnreasonableGPSTimeDifference )
						{
							_stprintf( szInfo, TEXT("%.6lf"), dSecsDiff );

							CEMSLogHelper::LogAlarmMsg( EMS_MAST_GPSCLOCK_DIFF, szInfo );
						}
						// else assume that the data is invalid
					}
				}
			}

			_UpdateTimeGPSError( hr );

			m_lpGpsClock->Close();
		}
	}
}


void COrbitManagerService::_UpdateTimeGPSError( EMS_RESULT hr )
{
	// Was there an error in a function call to the GPS?
	if ( hr != EMS_OK )
	{
		// Is this the first detection ...
		if ( m_oTimeGPSErrorDetected.IsZero() )
		{
			m_oTimeGPSErrorDetected.SetTime( c_sysClock.GetTime() );
			m_hrFirstGPSError = hr;
		}
		// Has it lasted long enough that we want to report it?
		else if ( m_oTimeGPSErrorDetected.SecondsDifferent( c_sysClock.GetTime() ) > m_dSecondsBeforeReportGPSFailure )
		{
			//snl- removing this alarm since we dont need javad gps clock check anymore as per Lucas
			//CEMSLogHelper::LogAlarmMsg( EMS_MAST_GPSCLOCK_ERROR, m_hrFirstGPSError );
			m_oTimeGPSErrorDetected.ResetTime();
			m_hrFirstGPSError = EMS_OK;
		}
	}
	else
	{
		m_oTimeGPSErrorDetected.ResetTime();
		m_hrFirstGPSError = EMS_OK;
	}
}


void COrbitManagerService::_InitSecondsBeforeReportGPSAlarm()
{
	double	dSecondsBefore = -1.0;
	double	dUnreasonable = -1.0;
	double	dAllowedDiff = -1.0;

	MEOSystemClient		oMeoSysClient;
	LPConfig*			pLPConf = NULL;

	try
	{
		pLPConf = oMeoSysClient.getLPById( CCBootstrap::GetThisSubsystemId() );

		if( pLPConf )
		{
			dSecondsBefore = double( pLPConf->GetSecondsBeforeReportGpsFailure() );
			dUnreasonable = double( pLPConf->GetSecondsUnreasonableGpsTimeDifference() );
			dAllowedDiff = double( pLPConf->GetAllowedGpsTimeDifference() );

			delete pLPConf;
			pLPConf = NULL;
		}

		if ( dAllowedDiff >= 0 )
			m_dAllowedGPSTimeDifference = dAllowedDiff;
		else
			m_dAllowedGPSTimeDifference = c_dAllowedGPSTimeDifference;

		if ( dSecondsBefore >= 0 )
			m_dSecondsBeforeReportGPSFailure = dSecondsBefore;
		else
			m_dSecondsBeforeReportGPSFailure = c_dSecondsBeforeReportGPSFailure;

		if ( dUnreasonable >= 0 )
			m_dUnreasonableGPSTimeDifference = dUnreasonable;
		else
			m_dUnreasonableGPSTimeDifference = c_dUnreasonableGPSTimeDifference;
	}
	catch ( ... )
	{
		if ( pLPConf )
		{
			delete pLPConf;
			pLPConf = NULL;
		}
		throw;
	}

	return;
}


EMS_RESULT COrbitManagerService::_OpenLogger()
{
    CEMSOrbitManagerConfig *config = CEMSOrbitManagerConfig::GetConfig();
    EMS_RESULT hr = EMS_OK;

	try
	{
		CEMSLogHelper::Init( config->GetLutID(), EMSLOGCAT_OrbitManager );
	}
	catch( CEMSException e )
	{
		hr = e.GetErrCode();
	}
	catch( ... )
	{
		hr = EMS_EXCEPTION;
	}
    config->Release();

    return hr;
}

void _JournalException( CEMSException &e )
{
	CEMSLogEvent		logEvent( c_wszServiceName );

	CEMSLogMsgParam	params;
	params.Add( e.GetFileName() );
	params.Add( e.GetLineNumber() );
	params.AddX( e.GetErrCode() );

	logEvent.ReportEventW(	EMSLogMsgAlarm,
							EMS_OM_EXCEPTION_TRACE,
							EMSLOGCAT_OrbitManager,
							params.GetCount(),
							params.GetParams() );
}


EMS_RESULT COrbitManagerService::_GetGNSS_Type( void )
{
	EMS_RESULT	hr = EMS_OK;
	char		szGnssType[ 64 ];
	MEOSystemClient		oMeoSysClient;
	LPConfig*			pLPConf = NULL;

	try
	{
		pLPConf = oMeoSysClient.getLPById( CCBootstrap::GetThisSubsystemId() );

		if( pLPConf )
		{
			memset( szGnssType, 0, sizeof(szGnssType) );
			strcpy( szGnssType, pLPConf->GetGNSSType().c_str() );
		
			delete pLPConf;
			pLPConf = NULL;
		}

		if ( strcmp(szGnssType, "Symmetricom") == 0 )
			m_eGnssType = GNSS_SYMMETRICOM;
		else if ( strcmp(szGnssType, "Javad") == 0  )
			m_eGnssType = GNSS_JAVAD;
		else
			hr = EMS_FALSE;
	}
	catch ( ... )
	{
		if ( pLPConf )
		{
			delete pLPConf;
			pLPConf = NULL;
		}
		throw;
	}

	return hr;
}

void COrbitManagerService::_QueueEphemeris( const EMSSCALEDEPHEMERISDATAEX& crEphem )
{
	m_queueOutputEphemeris.Push( crEphem );
}

EMS_RESULT COrbitManagerService::_OutputQueuedEphemeris()
{
	EMS_RESULT hr = EMS_OK;

	EMSSCALEDEPHEMERISDATAEX* aData = NULL;

	try
	{
		ULONG ulRecs = m_queueOutputEphemeris.Count();

		if( ulRecs > 0 )
		{
			aData = new EMSSCALEDEPHEMERISDATAEX[ulRecs];

			if( !aData )
			{
				THROW_NOMEMORY_EXCEPTION();
			}

			memset( aData, 0, ulRecs*sizeof(EMSSCALEDEPHEMERISDATAEX));

			for( ULONG l = 0; l < ulRecs; l++ )
			{
				aData[l] = m_queueOutputEphemeris.Pop();
			}

			hr = _OutputEphemeris( ulRecs, aData );

			delete[] aData;
			aData = NULL;
		}
	}
	catch( ... ) 
	{
		if( aData )
		{
			delete[] aData;
			aData = NULL;
		}

		throw;
	}

	return hr;
}

void
COrbitManagerService::_InitMQUrl()
{
	if( m_szMQUrl.empty() )
	{
		MEOLUTConfig* pConfig = NULL;
		try
		{
			MEOSystemClient oMEOSys;
			pConfig = oMEOSys.getMEOLUTConfig();
			if( pConfig )
			{
				m_szMQUrl = pConfig->GetMQUrl();
				delete pConfig;
				pConfig = NULL;
			}
		}
		catch( ... )
		{
			if( pConfig )
			{
				delete pConfig;
				pConfig = NULL;
			}
			throw;
		}
	}
}

EMS_RESULT COrbitManagerService::_OutputEphemeris( const ULONG culRecs,
												   const EMSSCALEDEPHEMERISDATAEX caEphemeris[  ] )
{
	EMS_RESULT hr = EMS_OK;

	_InitMQUrl();

	try
	{
		// Use the Ephemeris XML Adaptor to perform the Ephemeris conversion to XML string
		// based on the definition in orbit.xsd 
		CHGTEphemerisXMLAdaptor oEphemerisXMLAdaptor;
		std::string szEphemerisXML = oEphemerisXMLAdaptor.GetEphemerisXMLString( culRecs, caEphemeris );

		if( !szEphemerisXML.empty() )
		{
			std::string szMQTopicName( ms_szEphemerisMQTopicName );
			MQProducer oMQProd( m_szMQUrl,	szMQTopicName, 1, true );

			oMQProd.sendMessage( szEphemerisXML.c_str() );

				//char szFilename[128];
				//sprintf( szFilename, "d:\\EphemerisList_%I64d.xml", CEMSUniqueTimeProvider::GetInstance()->GetTime().intTime );
				//FILE* fp = fopen( szFilename, "w+");
				//fprintf( fp, szEphemerisXML.c_str() );
				//fclose( fp );
		}
		return hr;
	}
	catch( ... )
	{
		throw;
	}
}

void
COrbitManagerService::_DoGPSSynchWithDateOverride( const EMSTIME& timeGPS )
{
	CEMSTime currentTime = CEMSSystemClock::GetTime();

	EMSTIMEFIELDS currentFields;
	memset( &currentFields, 0, sizeof(currentFields));
	
	currentTime.GetTime( &currentFields );

	EMSTIMEFIELDS gpsFields;
	memset( &gpsFields, 0, sizeof(gpsFields));
	CEMSTime gpsTime(timeGPS);
	
	gpsTime.GetTime( &gpsFields );

	if( currentFields.nYear != gpsFields.nYear ||
		currentFields.nMonth != gpsFields.nMonth ||
		currentFields.nDay != gpsFields.nDay )
	{
		// Override the date portion of the time then using the system clock.
		gpsFields.nYear = currentFields.nYear;
		gpsFields.nMonth = currentFields.nMonth;
		gpsFields.nDay = currentFields.nDay;
		gpsFields.nJulianDay = currentFields.nJulianDay;
		gpsFields.nDayOfWeek = currentFields.nDayOfWeek;

		CEMSTime newTime;
		newTime.SetTime( &gpsFields );

		// Now check if the difference meets the threshold value.
		double dSecsDiff = fabs( currentTime.SecondsDifferent( newTime ) );

		TCHAR szInfo[64];

		if ( dSecsDiff < m_dAllowedGPSTimeDifference )
		{
			// Ticket 23488: Only change if the difference is more than twice the clock resolution
			// (To make sure that not trying to synchronize to a finer resolution that the computer 
			// actually can support)
			if ( dSecsDiff > 2*c_dClockResolution  )
			{
				SYSTEMTIME systemTime;

				systemTime.wYear = gpsFields.nYear;

				systemTime.wMonth = gpsFields.nMonth;

				systemTime.wDay = gpsFields.nDay;

				systemTime.wHour = gpsFields.nHour;

				systemTime.wMinute = gpsFields.nMinute;

				systemTime.wSecond = gpsFields.nSecond;

				systemTime.wMilliseconds = (WORD)( gpsFields.lNanosecond / 1000000 );

				if ( SetSystemTime( &systemTime ) )
				{
					sprintf( szInfo, TEXT("%.6lf"), currentTime.SecondsDifferent( newTime ) );

					CEMSLogHelper::LogInfoMsg( EMS_MAST_GPSCLOCK_CHANGE, szInfo );
				}
			}
		}
		else
		{
			sprintf( szInfo, TEXT("%.6lf"), dSecsDiff );

			CEMSLogHelper::LogAlarmMsg( EMS_MAST_GPSCLOCK_DIFF, szInfo );
		}

	}
}

BOOL
COrbitManagerService::_CheckForGPSDateOverride()
{
	BOOL bOverride = FALSE;
	MEOSystemClient	oMeoSysClient;
	LPConfig*		pLPConf = NULL;

	try
	{
		pLPConf = oMeoSysClient.getLPById( CCBootstrap::GetThisSubsystemId() );

		if( pLPConf )
		{
			bOverride = pLPConf->GetOverrideDateOnSync();
		
			delete pLPConf;
			pLPConf = NULL;
		}

	}
	catch ( ... )
	{
		if ( pLPConf )
		{
			delete pLPConf;
			pLPConf = NULL;
		}
		throw;
	}

	return bOverride;
}

void 
COrbitManagerService::_ReportStatus( ULONG ulNbConnFailure )
{
	// Report Connection status
	if ( ulNbConnFailure == 0 )
	{
		_UpdateGNSSStatus( c_ulGnssConnectId, EMS_STATUS_OK, L"Connectivity",
							   L"Connecting to GNSS succeeded." );
	}
	else if ( (ulNbConnFailure == 1) || (ulNbConnFailure == 2) )
	{
		_UpdateGNSSStatus( c_ulGnssConnectId, EMS_STATUS_WARNING, L"Connectivity",
							   L"Connecting to GNSS failed for 1 or 2 constellation(s)." );
	}
	else if ( ulNbConnFailure == 3 )
	{
		_UpdateGNSSStatus( c_ulGnssConnectId, EMS_STATUS_ERROR, L"Connectivity",
							   L"Connecting to GNSS failed for all constellations." );
	}

	// Report Satellite's status
	if ( m_wszGNSSSatMsg.empty() )
	{
		_UpdateGNSSStatus( c_ulGnssSatId, EMS_STATUS_OK, L"Satellites",
							L"Configured satellites are healthy." );
	}
	else
	{
		_UpdateGNSSStatus( c_ulGnssSatId, EMS_STATUS_WARNING, L"Satellites", m_wszGNSSSatMsg );
	}

}

void 
COrbitManagerService::_UpdateGNSSStatus( ULONG ulComponentId, EMSCOMPONENTSTATUS eStatus, 
										 std::wstring wszDesc, std::wstring wszGNSSErrorMsg )
{
	if( m_pStatusBroadcast )
	{
		EMSTIME timeNow = CEMSSystemClock::GetTime();

		m_pStatusBroadcast->BroadcastStatus( c_ulGnssSubsystemId, ulComponentId, timeNow, eStatus, 
											 wszDesc.c_str(), wszGNSSErrorMsg.c_str() );
	}
}
int COrbitManagerService::_GetSatelliteId()
{
	int satCount = 0;
	memset( m_ulSatIDs, 0, sizeof( m_ulSatIDs ) );
	list<SatConfig*> lstSatConfig;
	try
	{
		SatClient oSatClient( CCBootstrap::GetConfigServerHost(), CCBootstrap::GetConfigServerPort() );
	
		lstSatConfig = oSatClient.getAll();

		if ( !lstSatConfig.empty() )
		{
			list<SatConfig*>::iterator Iter;

			for( Iter = lstSatConfig.begin(); (Iter != lstSatConfig.end()); Iter++ )
			{
				m_ulSatIDs[satCount ] = (*Iter)->GetSatID();
				satCount++;
			}

			oSatClient.ClearSatConfigList( lstSatConfig );
		}
	}
	catch( ... )
	{
		//Clear the list
		SatClient::ClearSatConfigList( lstSatConfig );
	}

	return satCount;

}

list<HGTMEOORBITVECTOR>
COrbitManagerService::_GetOrbitVectorList()
{
	EMS_RESULT	hr = EMS_OK;
	EMSTIMECOORD timeCoord;
	ULONG ulOrbitNumber;
	ULONG ulCount = 0;
	EMSTIME startTime = CEMSSystemClock::GetTime();
	HGTMEOORBITVECTOR	orbitVector;
	list<HGTMEOORBITVECTOR>  lstOrbtVtr ;
	lstOrbtVtr.clear();

	// Get the satellite Ids
	int nSatelliteCount = _GetSatelliteId();
	if( m_lpOrbit && (nSatelliteCount > 0) )
	{
		for( int j = 0; j < nSatelliteCount; j++ )
		{
			ulOrbitNumber = 0;
			hr = m_lpOrbit->GetOrbitNumber( m_ulSatIDs[j], startTime, &ulOrbitNumber );
			if( hr == EMS_OK )
			{
				memset( &timeCoord, 0, sizeof( timeCoord ) );
				hr = m_lpOrbit->EarthFixedOrbit( m_ulSatIDs[j], &startTime, 1, &timeCoord, &ulCount );
			}
			if( hr == EMS_OK )
			{
				memset( &orbitVector, 0, sizeof(orbitVector) );

				orbitVector.ulSatID =  m_ulSatIDs[j];
				orbitVector.ulOrbNum = ulOrbitNumber; 
				CEMSTime oTime( timeCoord.vTime );
				oTime.GetTime( &(orbitVector.tmfldsDate) );
				orbitVector.vectorPosVel.radius.dX = timeCoord.coord.radius.fX;
				orbitVector.vectorPosVel.radius.dY = timeCoord.coord.radius.fY;
				orbitVector.vectorPosVel.radius.dZ = timeCoord.coord.radius.fZ;
				orbitVector.vectorPosVel.velocity.dX = timeCoord.coord.velocity.fX;
				orbitVector.vectorPosVel.velocity.dY = timeCoord.coord.velocity.fY;
				orbitVector.vectorPosVel.velocity.dZ = timeCoord.coord.velocity.fZ;

				lstOrbtVtr.push_back( orbitVector );
			}
		}
	}

	return ( lstOrbtVtr );
}

EMS_RESULT COrbitManagerService::_ExportDataToMCC()
{
	//Export data to MCC
	EMS_RESULT	hr = EMS_OK;
	list<HGTMEOORBITVECTOR>	lstOrbitVector;
	lstOrbitVector.clear();

	try
	{
		lstOrbitVector = _GetOrbitVectorList();
		/* Use the OrbitExtMsg XML Adaptor to perform the OrbitVector conversion to XML string
		 based on the definition in orbitExtMsg.xsd  */
		CHGTOrbitExtMsgXMLAdaptor oOrbitVectorXMLAdaptor;
		std::string szOrbitVectorXML = oOrbitVectorXMLAdaptor.GetOrbitExtMsgXMLString( lstOrbitVector );

		if( !szOrbitVectorXML.empty() )
		{
			std::string szMQTopicName( "OrbitDataToMCC.xml" );
			std::string szMQUrl( "tcp://localhost:61616" );
			MQProducer oMQProd( szMQUrl,	szMQTopicName, 1, true );

			oMQProd.sendMessage( szOrbitVectorXML.c_str() );
		}
	}
	catch( ... )
	{
		lstOrbitVector.clear();
		throw;
	}
	lstOrbitVector.clear();
	EMSTIME timeNow = CEMSSystemClock::GetTime();
	m_oTimeLastMCCUpdate=timeNow;
	return hr;
}
bool 
COrbitManagerService::_IsTimeToSend() const
{
	bool bRet = false;

	if( 0 == m_oTimeLastMCCUpdate.intTime )
	{
		bRet = true;
	}
	else
	{
		EMSTIME timeNow = CEMSSystemClock::GetTime();

		INT64 i64CheckNanoSeconds = ( ((INT64) 24 ) * ((INT64) 3600) * ((INT64) 1000000000) );
		
		if( (timeNow.intTime - m_oTimeLastMCCUpdate.intTime) >= i64CheckNanoSeconds )
		{
			bRet = true;
		}
	}

	return bRet;
}

EMS_RESULT COrbitManagerService::_OutputOrbitsToMCC()
{
	EMS_RESULT hr = EMS_OK;
	bool bsendToMCC = _IsTimeToSend(); 
	if(bsendToMCC)
	{
		hr = _ExportDataToMCC();
	}

	return hr;
}


int main(int argc, char* argv[])
{
	EMS_RESULT hr = EMS_OK;
	bool bComInit = false;
	bool bAMQInit = false;

	try
	{
		hr = CoInitializeEx( 0, COINIT_MULTITHREADED );

		// This call should always succeed.
		if( hr != EMS_OK )
		{
			THROW_RUNTIME_EXCEPTION(hr);
		}
		else
			bComInit = true;

		{
			xercesc::XMLPlatformUtils::Initialize();
			// Initialize ActiveMQ library once.
			activemq::library::ActiveMQCPP::initializeLibrary();
			bAMQInit = true;

			COrbitManagerService oOMService;

			if ( (argc > 1) && (*argv[1] == 'd') )
			{
				oOMService.RunAsService( FALSE );
			}

			oOMService.AllowPause( FALSE );

			oOMService.Run( c_szServiceName, argc, argv );
		}

		if( bAMQInit )
		{
			activemq::library::ActiveMQCPP::shutdownLibrary();
			xercesc::XMLPlatformUtils::Terminate();
		}

	}

	catch( CEMSException &e )
	{
		_JournalException( e );
	}

	catch( ... )
	{
		// To Do: Add log
	}

	if( bComInit )
		CoUninitialize();

	return 0; 
}
