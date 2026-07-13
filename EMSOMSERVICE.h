#ifndef __EMSOMSERVICE_H__
#define __EMSOMSERVICE_H__

#include "eservice.h"
#include "emstle.h"
#include "pksink.h"
#include "pksource.h"
#include "EMSEXCPT.h"
#include "gpsclock.h"		// GPS Clock Object
#include "emsgpsephem.h"	// CEMSGPSEphemeris
#include "emsSymgpsephem.h"	// CEMSSymGPSEphemeris
#include "emsJavgpsephem.h"	// CEMSSymGPSEphemeris
#include "emsprocessTLEMEO.h"	// CEMSProcessTLE
#include "objectqueue.h"
#include "mtl.h"
#include "StatusBroadcaster.h"
#include "TLEConsumer.h"
#include "EphemConsumer.h"
#include "MCCTLEConsumer.h"
#include "EMSEXTMSG.h"

typedef enum tagCmdType
{	GNSS_UNKNOWN		= 0,
	GNSS_SYMMETRICOM	= 1,
	GNSS_JAVAD			= 2
} EMSGNSSTYPE;

const wchar_t c_wszServiceName[] = L"EMS600OrbitManager";
const TCHAR c_szServiceName[] = TEXT("EMS600OrbitManager");
const TCHAR c_szComponent[]		= TEXT("OrbitManager");

class COrbitManagerService : public CEMSService
{
public:
    COrbitManagerService();
    virtual ~COrbitManagerService();

protected:
    virtual EMS_RESULT StartEMSService( DWORD dwArgc, LPTSTR *lpszArgv );
    virtual EMS_RESULT StopEMSService( void );
    virtual EMS_RESULT PauseEMSService( void );
    virtual EMS_RESULT ContinueEMSService( void );
    virtual EMS_RESULT InstallEMSService( void );
    virtual EMS_RESULT RemoveEMSService( void );
    virtual BOOL StopIsEMSAccepted( void );
//    virtual void SendShutdown( void );
    virtual void ReleaseCOMObjects();
    virtual void InitCOMObjects();

private:
	EMS_RESULT _GetGNSS_Type( void );
    EMS_RESULT _ServiceProcessLoop( void );
    void _OpenSinks();
	void _CloseSinks();
	void _OpenSources();
	void _CloseSources();
    EMS_RESULT _OpenLogger( void );
    EMS_RESULT _ProcessRcvdOrbit();
    void _ReleaseServiceObjects();
	EMS_RESULT _Initialize();
	EMS_RESULT _InitGNSS();
	EMS_RESULT _InitJavEphemData();
	EMS_RESULT _RewriteOrbits();
	EMS_RESULT _CheckOrbitsAge();
	void	_Check_GNSSTime();
	void	_Check_GNSSEphemeris();

	void	_CheckTimeZone();
	void	_CheckSymTime();
	bool	_CheckSymEphemeris( );

	void	_CheckJavTime();
	EMS_RESULT _CheckJavEphemeris( );
	EMS_RESULT _CheckJavGpsEphemeris( );
	EMS_RESULT _CheckJavGalEphemeris( );
	EMS_RESULT _CheckJavGloEphemeris( );

	EMS_RESULT _SetCheckEphemerisTimer( bool bQuick );
	void	   _UpdateTimeGPSError( EMS_RESULT hr );
	void	   _InitSecondsBeforeReportGPSAlarm();
	void		_QueueEphemeris( const EMSSCALEDEPHEMERISDATAEX& crEphem );
	EMS_RESULT		_OutputQueuedEphemeris();
	void		_InitMQUrl();
	EMS_RESULT	_OutputEphemeris( const ULONG culRecs,
								  const EMSSCALEDEPHEMERISDATAEX caEphemeris[  ] );

	EMS_RESULT		_OutputOrbitsToMCC();
	bool			_IsTimeToSend() const;
	EMS_RESULT		_ExportDataToMCC();
	int				_GetSatelliteId();
	list<HGTMEOORBITVECTOR>	_GetOrbitVectorList();

	// Ticket 97394
	BOOL _CheckForGPSDateOverride();
	void _DoGPSSynchWithDateOverride( const EMSTIME& timeGPS );

	void _UpdateGNSSStatus( ULONG ulComponentId, EMSCOMPONENTSTATUS eStatus, 
							std::wstring wszDesc, std::wstring wszGNSSErrorMsg );
	void _Check_TimeAccuracy();
	void _ReportStatus( ULONG ulNbConnFailure );

	// data members
	double						m_dCheckEphemerisPeriod;

    EMSGNSSTYPE					m_eGnssType;
    BOOL                        m_bShutdown;
    DWORD                       m_dwHandleCount;
    HANDLE                      m_hEventStop;
    HANDLE                      m_hEventSignal;
    HANDLE                      m_hTimerCheckClock;
	HANDLE						m_hTimerCheckEphemeris;
	HANDLE						m_hEvent[5];
	BOOL						m_bPaused;
    CEMSPacketSink              *m_pSinkOrbitRecords;
	CEMSPacketSource			*m_pOrbitRecordsSrc;

	double						m_dUnreasonableGPSTimeDifference;
	double 						m_dAllowedGPSTimeDifference;
	CEMSTime					m_oTimeGPSErrorDetected;
	EMS_RESULT					m_hrFirstGPSError;
	double						m_dSecondsBeforeReportGPSFailure;

	LPEMSGPSCLOCK 				m_lpGpsClock;
	LPEMSORBIT					m_lpOrbit;
//	LPEMSGPSEPHEMERIS			m_lpGpsEphemeris;	
	LPVOID						m_lpGpsEphemeris;
	LPEMSSATELLITEINFO6			m_lpSatInfo;
	CEMSSymGPSEphemeris			m_SymGpsEphemeris;
	CEMSJavGPSEphemeris			m_JavGpsEphemeris;
	CEMSProcessTLEMEO			m_gpsProcessTLE;
	bool						m_gpsFirstSatellite;

    float                       m_fTimeZoneBias;
    ULONG                       m_ulLutID;
	CEMSTime					m_oTimeNoEphemReceived;

	EMSTIME					    m_oTimeLastMCCUpdate;
	unsigned long 				m_ulSatIDs[ 128 ];

	unsigned long				m_ulGnssErrorCount;



	// Ticket 97394
	BOOL						m_bOverrideGPSDate;

	CEMSObjectQueue<EMSSCALEDEPHEMERISDATAEX> m_queueOutputEphemeris;
	IEMSTransmitEphemeris*		m_pMTLTxEphem;

	IEMSStatusBroadcaster*		m_pStatusBroadcast;
	std::wstring				m_wszGNSSSatMsg;

	TLEConsumer*				m_tleConsumer;
	EphemConsumer*              m_pEphemConsumer;
	MCCTLEConsumer*				m_pMccTleConsumer;

	std::string					m_szMQUrl;
	static const char*      ms_szEphemerisMQTopicName;
};

#endif
