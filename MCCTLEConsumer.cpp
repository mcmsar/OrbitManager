/****************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
*****************************************************************************/

#pragma warning(disable:4786)
#define WIN32_LEAN_AND_MEAN // To prevent conflict with ActiveMQ class decaf::lang::Thread and defines in winspool.h

#define INITGUID
#include <initguid.h>
#include <windows.h>
#include "MCCTLEConsumer.h"
#include "LogMsgParam.h"
#include "LogHelper.h"
#include "EMSEXCPT.H"
#include "MccOrbitTextAccessor.h"

#include "emsexcpt.h"
#include "convutility.h"
#include <errno.h>
#include "ccbootstrap.h"
#include "emsorbit.h"
#include "emsatinf.h"
#include "EMSPIPE.h"
#include "PKSOURCE.h"
#include "LEODEFNS.h"
#include "emstle.h"
#include "emstleconv.h"
#include "ConfigManagerProxyClsid.h"
#include "messages.h"

#include "satclient.h"
#include <iomanip>

namespace
{
	typedef enum PriorityDelayType
	{	
		UNKNWN = -1,
		TLE = 0,
		SIS	= 1,
		GSC	= 2,
		GSCPREDICTION	= 3		
	} PRIORITYDELAYTYPE;
};


const wchar_t* MCCTLEConsumer::ms_cwszLastRcvdFileName = L"D:\\LastRcvdMCCOrbits.txt";

MCCTLEConsumer::MCCTLEConsumer( const std::string& brokerURI,
						  const std::string& destinationName, 
						  int numMessages,
						  bool useTopic,
						  bool sessionTransacted,
						  int waitMillis ) : MQConsumer( brokerURI, destinationName, numMessages, useTopic, sessionTransacted, waitMillis ),
											 mutexCommands(NULL), m_hMessageEvent(NULL), m_ulLutID(0L)
{
	apr_pool_t *mp = NULL;
	apr_pool_create(&mp, NULL); 
	apr_thread_mutex_create(&mutexCommands, APR_THREAD_MUTEX_UNNESTED, mp);
	m_hMessageEvent = CreateEvent( NULL, FALSE, FALSE, NULL );

	_Initialize();
}

MCCTLEConsumer::~MCCTLEConsumer()
{
	if( mutexCommands )
	{
		apr_thread_mutex_destroy( mutexCommands );
		mutexCommands = NULL;
	}
	if( m_hMessageEvent )
	{
		CloseHandle( m_hMessageEvent );
		m_hMessageEvent = NULL;
	}
}

void
MCCTLEConsumer::_Initialize()
{
	try
	{
	}
	catch ( ... )
	{
		throw;
	}
}

void 
MCCTLEConsumer::onMessage( const Message* message )
{
	static int count = 0;

	try
    {
        count++;
        const TextMessage* textMessage =
            dynamic_cast< const TextMessage* >( message );
        string text = "";

        if( textMessage != NULL ) {
            text = textMessage->getText();

			if( !text.empty() )
			{
				try 
				{
					CEMSLogHelper::LogMsg( EMSLogMsgInfo, EMS_OM_NEW_TLE_UPDATE );
					FILE* fpSarsat = NULL;

					apr_thread_mutex_lock( mutexCommands );
					/////////////////////////////
					fpSarsat = _wfopen( ms_cwszLastRcvdFileName, L"w+" );

					if( fpSarsat )
					{
						fprintf( fpSarsat, "%s", text.c_str() );
						fclose( fpSarsat );
						fpSarsat = NULL;
						_SetOrbits();
					}
					else
					{
						// throw an exception.
					}
					/////////////////////////////
					apr_thread_mutex_unlock( mutexCommands );
				}
				catch( ... ) 
				{
					CEMSLogMsgParam params;
					params.Add( "error in parsing the TLE data." );
					CEMSLogHelper::LogMsg( EMSLogMsgAlarm, EMS_OM_TLE_UPDATE_FAILURE, params );
					apr_thread_mutex_unlock( mutexCommands );
					throw;
				}
			}

        } else {
            text = "NOT A TEXTMESSAGE!";
        }

        //printf( "Message #%d Received: %s\n", count, text.c_str() );
		SetEvent( m_hMessageEvent );

    } 
	catch (CMSException& e) 
	{
        e.printStackTrace();
    }

    // Commit all messages.
    if( this->sessionTransacted ) 
	{
        session->commit();
    }

    // No matter what, tag the count down latch until done.
    doneLatch.countDown();
}


std::string MCCTLEConsumer::_ConvertToDateTimeStringWithNS( INT64 nanoSecs )
{
	const std::string cwszDateTimeSep = ":";
	const std::string cwszSlashSep = "/";

	std::stringstream strmRet;
	EMSTIME eTime;
	eTime.intTime =  nanoSecs ;
	CEMSTime oTime( eTime );

	EMSTIMEFIELDS tmFields;
	memset( &tmFields, 0, sizeof(EMSTIMEFIELDS) );

	oTime.GetTime( &tmFields );

	
	strmRet << tmFields.nYear << cwszSlashSep << std::setw( 2 ) << std::setfill( '0' ) <<
				tmFields.nMonth << cwszSlashSep << std::setw( 2 ) << std::setfill( '0' ) <<
				tmFields.nDay << " " << std::setw( 2 ) << std::setfill( '0' ) <<
				tmFields.nHour << cwszDateTimeSep << std::setw( 2 ) << std::setfill( '0' ) <<
				tmFields.nMinute << cwszDateTimeSep << std::setw( 2 ) << std::setfill( '0' ) <<
				tmFields.nSecond << cwszDateTimeSep << std::setw( 4 ) << std::setfill( '0' ) <<
				tmFields.lNanosecond/100000;

	return strmRet.str();

}

double MCCTLEConsumer::_GetPriorityDelayValueFromSatID ( SatConfig* satConfig, double val)
{
	if( !satConfig )
		return -1;
	if( val == SIS )
	{
		return satConfig->GetPriorityDelaySIS();;
	}
	else if( val == GSC )
	{
		return satConfig->GetPriorityDelayGSC();
	}
	else if( val == GSCPREDICTION)
	{
		return satConfig->GetPriorityDelayGSCPredict();
	}
	else if( val == TLE )
	{
		return satConfig->GetPriorityDelayTLE();
	}
	return -1;
}


void
MCCTLEConsumer::_SetOrbits()
{
	CEMSMccOrbitTxtAccessor        oMccOrbitTxt;
	CEMSObjectMap<int, EMSTLEDATA2>  omapTLE2;

	oMccOrbitTxt.Load( MCCTLEConsumer::ms_cwszLastRcvdFileName );
	oMccOrbitTxt.GetTLE2List( omapTLE2 );

	int iCount = omapTLE2.Count();

	if( 0 < iCount )
	{
		IEMSOrbit2*         pOrbit2 = NULL;
		IEMSSatelliteInfo*  pSatelliteInfo = NULL;
		IEMSDataPipeline*   pDataPipeline = NULL;
		CEMSPacketSource*   pTLEDataSource = NULL;

		try
		{
			EMSTLERECORD  tleRecord;
			ULONG         ulBytesSent = 0;

			EMS_RESULT hr = CoCreateInstance( CLSID_EMSOrbit, NULL, CLSCTX_ALL, IID_IEMSOrbit2, (void**) &pOrbit2 );

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			if( !pOrbit2 )
			{
				THROW_NULL_POINTER_EXCEPTION();
			}
			
			if( CCBootstrap::IsMEOSystem() )
			{
				hr = CoCreateInstance( CLSID_EMSConfigProxy, 0, CLSCTX_ALL, 
												IID_IEMSSatelliteInfo, (void**) &pSatelliteInfo);
			}
			else
			{
				hr = CoCreateInstance( CLSID_EMSSatelliteInfo, 0, CLSCTX_ALL, IID_IEMSSatelliteInfo, 
													(LPVOID*)&pSatelliteInfo );
			}

			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			if( !pSatelliteInfo )
			{
				THROW_NULL_POINTER_EXCEPTION();
			}
			
			hr = CoCreateInstance( CLSID_EMSDataPipeline, 0, CLSCTX_ALL, IID_IEMSDataPipeline, 
											  (LPVOID*)&pDataPipeline );
			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}

			if( !pDataPipeline )
			{
				THROW_NULL_POINTER_EXCEPTION();
			}

			pTLEDataSource = new CEMSPacketSource( MEO_OMGR_TLE_DATA, sizeof( EMSTLERECORD ) );

			if( NULL == pTLEDataSource )
			{
				THROW_NOMEMORY_EXCEPTION();
			}

			hr = pDataPipeline->RegisterSource( pTLEDataSource );
			if( EMS_OK != hr )
			{
				THROW_RUNTIME_EXCEPTION(hr);
			}


			omapTLE2.MoveFirst();

			for( int i = 0; i < iCount; i++ )
			{
				ULONG ulSat = 0;
				int   iNoradID = 0;
				ULONG ulNoradID = 0;
				EMSTLEDATA2 emsTLE2;
				
				omapTLE2.GetNext( iNoradID, emsTLE2 );

				ulNoradID = iNoradID;
				hr = pSatelliteInfo->GetSatelliteID( ulNoradID, &ulSat );

				if( EMS_OK == hr && (0 != ulSat) )
				{
					EMSTIME     tmTime;
					EMSTLEDATA2 emsTLE2Current;
					memset( &emsTLE2Current, 0, sizeof(EMSTLEDATA2) );

					tmTime.intTime = 0;

					hr = pOrbit2->GetSatelliteTLE2( ulSat, tmTime, &emsTLE2Current );

					

					//if( emsTLE2Current.tle.timeEpoch.intTime < emsTLE2.tle.timeEpoch.intTime )
					{
						if( EMS_OK == hr )
						{
							//snl change for orbit value priority
							SatClient oSatClient( CCBootstrap::GetConfigServerHost(), CCBootstrap::GetConfigServerPort() );
							SatConfig* satResult = oSatClient.getById( CEMSConversionUtil::ConvertToStringA( ulSat ) );
							INT64  newPriorityDelay = (INT64)(  (  _GetPriorityDelayValueFromSatID( satResult, emsTLE2.tle.fCoVarMatrix[0] ) ) * 6e10 );
							INT64 oldPriorityDelay = (INT64)(  (_GetPriorityDelayValueFromSatID( satResult, emsTLE2Current.tle.fCoVarMatrix[0] ) ) * 6e10 );
							//check validation equation 
							INT64 lsEquation = (emsTLE2.tle.timeEpoch.intTime - newPriorityDelay);
							INT64 rsEquation = ( emsTLE2Current.tle.timeEpoch.intTime - oldPriorityDelay );
							CEMSLogMsgParam	paramOrbitSrcInfo(3);
							paramOrbitSrcInfo.Add( CEMSConversionUtil::ConvertToStringA( ulSat ).c_str() );
							paramOrbitSrcInfo.Add( "TLE");
							BOOL bValid =   (lsEquation > rsEquation);

							std::ostringstream str;
							str.precision(0);
							if( bValid )
							{
								emsTLE2.tle.fCoVarMatrix[0] = TLE;	//TLE 
								hr = CEMSTLEConvert::TLEData2toTLERecord( &tleRecord, &emsTLE2, ulSat, 0.0, 0.0, FALSE );

								tleRecord.ulLutID = m_ulLutID;

								hr = pTLEDataSource->Write( (LPBYTE)&tleRecord, sizeof( EMSTLERECORD ), &ulBytesSent );
								if( hr == EMS_OK )
									str << "satisfy [(" ;


							}
							else
								str << "not satisfy [(" ;

							

							str << _ConvertToDateTimeStringWithNS(emsTLE2.tle.timeEpoch.intTime) << " - " <<
											_GetPriorityDelayValueFromSatID( satResult, emsTLE2.tle.fCoVarMatrix[0] ) << " mins) > ("
											<< _ConvertToDateTimeStringWithNS(emsTLE2Current.tle.timeEpoch.intTime) << " - " <<
											_GetPriorityDelayValueFromSatID( satResult, emsTLE2Current.tle.fCoVarMatrix[0] )  << " mins)]"; //=[";


							/*str << "(" << std::fixed << ConvertToDateTimeStringWithNS( lsEquation ) << ")>(" 
								<< ConvertToDateTimeStringWithNS( rsEquation )
								<< ")]" << std::endl;*/
							paramOrbitSrcInfo.Add( str.str().c_str() );
							if( !bValid )//valid case will be logged by SetNewTLE where this message will be processed again
								CEMSLogHelper::LogInfoMsg( EMS_MAST_ERR_ORBIT_SOURCE_PRIORITY, paramOrbitSrcInfo  );

						}
					}
				}
				// The system is not configured to update this satellite.
			}

			pSatelliteInfo->Release();
			pSatelliteInfo = NULL;
			pOrbit2->Release();
			pOrbit2 = NULL;
			pDataPipeline->UnRegisterSource( pTLEDataSource );
			pTLEDataSource->Release();
			pTLEDataSource = NULL;
			pDataPipeline->Release();
			pDataPipeline = NULL;
		}
		catch( ... )
		{
			if( pSatelliteInfo )
			{
				pSatelliteInfo->Release();
				pSatelliteInfo = NULL;
			}
			
			if( pOrbit2 )
			{
				pOrbit2->Release();
				pOrbit2 = NULL;
			}

			if( pTLEDataSource )
			{
				if( pDataPipeline )
				{
					pDataPipeline->UnRegisterSource( pTLEDataSource );
				}
				pTLEDataSource->Release();
				pTLEDataSource = NULL;
			}
			
			if( pDataPipeline )
			{
				pDataPipeline->Release();
				pDataPipeline = NULL;
			}
		}
	}
}




