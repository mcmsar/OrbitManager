/****************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
*****************************************************************************/

#include "LogMsgParam.h"
#include "LogHelper.h"
#include "EMSEXCPT.H"
#include "emsprocessTLEMEO.h"
#include "EphemConsumer.h"
#include "fileutility.h"
#include "convutility.h"
#include "formattedfilestream.h"
#include "GAL_Ephem.h"
#include "GPSEPHEM.h"
#include "EMSOMMSGS.h"
#include "EMSCONST.h"
#include "EMSTLEConv.h"
#include "EMSGPSConvert.h"
#include "emsclock.h"		// CEMSSystemClock


const wchar_t* EphemConsumer::ms_cwszLastRcvdFileName = L"D:\\LastRcvdEphem.xml";
EphemConsumer::EphemConsumer( const std::string& brokerURI,
							  const std::string& destinationName, 
							  int numMessages,
							  bool useTopic,
							  bool sessionTransacted,
							  int waitMillis ) : MQConsumer( brokerURI, destinationName, numMessages, useTopic, sessionTransacted, waitMillis ),
											mutexCommands(NULL), m_hMessageEvent(NULL), m_pGpsProcessTLE(NULL)
{
	apr_pool_t *mp = NULL;
	apr_pool_create(&mp, NULL); 
	apr_thread_mutex_create(&mutexCommands, APR_THREAD_MUTEX_UNNESTED, mp);
	m_hMessageEvent = CreateEvent( NULL, FALSE, FALSE, NULL );

	_Initialize();
}

EphemConsumer::~EphemConsumer()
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
EphemConsumer::_Initialize()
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
EphemConsumer::onMessage( const Message* message )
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
					FILE* fpSarsat = NULL;

					CEMSLogHelper::LogMsg( EMSLogMsgInfo, EMS_OM_NEW_EPHEMERIS_UPDATE );

					apr_thread_mutex_lock( mutexCommands );

					fpSarsat = _wfopen( ms_cwszLastRcvdFileName, L"w+" );

					if( fpSarsat )
					{
						fprintf( fpSarsat, "%s", text );
						fclose( fpSarsat );
						fpSarsat = NULL;
						_updateEphem( text );
					}
					else
					{
						// throw an exception.
					}
					
					apr_thread_mutex_unlock( mutexCommands );
				}
				catch( ... ) 
				{
					CEMSLogMsgParam params;
					params.Add( "error in parsing the ephemeris data." );
					CEMSLogHelper::LogMsg( EMSLogMsgAlarm, EMS_OM_EPHEMERIS_UPDATE_FAILURE, params );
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



void 
EphemConsumer::_updateEphem( string& xmlEphem )
{
	if( !xmlEphem.empty() )
	{
		std::istringstream istr (xmlEphem);
		::std::auto_ptr< ::ephemerisData::NAV_EphemForRlspBodyType >  pEphemMsgPtr = ::ephemerisData::ephemerisData (istr, xml_schema::flags::dont_validate);

		::ephemerisData::NAV_EphemForRlspBodyType* pEphemMsg = pEphemMsgPtr.get();

		if( pEphemMsg )
		{
			::ephemerisData::NAV_EphemForRlspBodyType::svEphemData_sequence seq = pEphemMsg->svEphemData();

			if( seq.size() > 0 )
			{
				for( int i = 0;  i < seq.size(); i++ )
				{
					EMS_RESULT hr = EMS_OK;

					
					::ephemerisData::NAV_EphemForRlspBodyType::svEphemData_type EphemObj = seq.at(i);
					//::NAV_EphemForRlspBodyType::  ::svEphem_type EpData = EphemObj.svEphem();
					::ephemerisData::svEphemDataType::svEphem_type ephData = EphemObj.svEphem();
					ULONG satid = ephData.satId();
					::ephemerisData::GalileoEphemerisDataType::t0e_type t0e = ephData.t0e();
					long lNano = ( (double)t0e.seconds() - ((int)t0e.seconds()) ) * 1000000000;
					CEMSTime oT0e( t0e.year(), t0e.month(), t0e.day(), t0e.hours(), t0e.minutes(), t0e.seconds(), lNano ) ;

					::ephemerisData::svEphemDataType::GST_UTCConversion_type UTCConv = EphemObj.GST_UTCConversion();
					
					EMSEPHEMERISDATA emsEphemData;
					memset( &emsEphemData, 0, sizeof(emsEphemData) );

					emsEphemData.ulSatPRN = satid - 400;
					emsEphemData.dTimeCollection = oT0e.GetTimeNano();
					emsEphemData.nWeekNum = UTCConv.wN();
					//emsEphemData.nWeekNum = EphemObj.WN();
					//emsEphemData.cCodeL2 = ;
					//emsEphemData.cL2PData = ;
					//emsEphemData.cSVAccRaw = ;
					//emsEphemData.cSVHealth = ;

					emsEphemData.nIODC = EphemObj.IOD();
					std::wstring widestr = std::wstring(EphemObj.source().begin(), EphemObj.source().end());
					
					//emsEphemData.dTGD = ;
					//emsEphemData.dTOC = ;
					//emsEphemData.dAF2 = ;
					//emsEphemData.dAF1 = ;
					//emsEphemData.dAF0 = ;
					//emsEphemData.dSVAcc = ;
					//emsEphemData.cIODE = ;
					//emsEphemData.cFitInterval = ;
					emsEphemData.dCRS = ephData.crs() / 1000.00;
					emsEphemData.dDeltaN = ephData.dn() * c_dPI;
					emsEphemData.dM0 = ephData.m0() * c_dPI;
					emsEphemData.dUC = ephData.cuc();
					emsEphemData.dE = ephData.e();
					emsEphemData.dCUS = ephData.cus();
					emsEphemData.dSqrtA = ephData.aSqRoot();
					
					
//					EMSTIME TimeWeek = CEMSGPSConvert::ConvertGPSTIMEtoEMSTIME( 0, emsEphemData.nWeekNum );
		/////////////CEMSTime oGST( 1999,8,22,0,0,0 );

					//lNano = 0L;//( (double)ephData.t0e().seconds() - ((int)ephData.t0e().seconds()) ) * 1000000000;
					//CEMSTime oT0e1( ephData.t0e().year(), ephData.t0e().month(), ephData.t0e().day(), ephData.t0e().hours(), ephData.t0e().minutes(), ephData.t0e().seconds(), lNano ) ;
					//double daysDif = oGST.DaysDifferent( oT0e1 );
					//double dWeeks = daysDif / 7.0;

					//emsEphemData.nWeekNum = (int)dWeeks;
					//long lWeekNum = (long)dWeeks;

					//double dWeekFraction = dWeeks - (double)lWeekNum;

					//long lSeconds = (long)(dWeekFraction * 7.0 * 86400.0);
					//
					//emsEphemData.dTOE = (double)lSeconds;
					//emsEphemData.dTimeCollection = (double)lSeconds;
					//////////////////////////////////
					lNano = ( (double)ephData.t0e().seconds() - ((int)ephData.t0e().seconds()) ) * 1000000000;
					
					
					CEMSTime oT0e1( ephData.t0e().year(), ephData.t0e().month(), ephData.t0e().day(), ephData.t0e().hours(), ephData.t0e().minutes(), ephData.t0e().seconds(), lNano ) ;
					//CEMSTime oStart( 1999, 8, 22, 0, 0, 0, 0);
					CEMSTime oStart( 2019, 4, 7, 0, 0, 0, 0);

					double dTotalTime = (double) ( oT0e1.GetTimeSeconds() - oStart.GetTimeSeconds() /*- UTCConv.dtLeapSec()*/ );
					emsEphemData.nWeekNum = (int) (dTotalTime / 7.0 / 86400.0); //convert to number of weeks
					emsEphemData.dTOE = dTotalTime - (double) emsEphemData.nWeekNum * 7.0 * 86400.0;


					emsEphemData.dTimeCollection = emsEphemData.dTOE;

					///////////////////////////////////////////

					//emsEphemData.dTOE = oT0e1.GetTimeNano();
					emsEphemData.dCIC = ephData.cic();
					emsEphemData.dOmegaO = ephData.omega0() * c_dPI;
					emsEphemData.dCIS = ephData.cis();
					emsEphemData.dIO = ephData.i0() * c_dPI;
					emsEphemData.dCrc = ephData.crc() / 1000.00;
					emsEphemData.dOmega = ephData.omega() * c_dPI;
					emsEphemData.dOmegaDot = ephData.omegaDot() * c_dPI;
					emsEphemData.dIDot = ephData.iDot() * c_dPI;
					emsEphemData.dAxis = ephData.aSqRoot() * ephData.aSqRoot();

					//////////////////////////////
					//emsEphemData.dCIC = ephData.cic();
					//emsEphemData.dOmegaO = ephData.omega0();
					//emsEphemData.dCIS = ephData.cis();
					//emsEphemData.dIO = ephData.i0();
					//emsEphemData.dCrc = ephData.crc();
					//emsEphemData.dOmega = ephData.omega();
					//emsEphemData.dOmegaDot = ephData.omegaDot();
					//emsEphemData.dIDot = ephData.iDot();
					//emsEphemData.dAxis = ephData.aSqRoot() * ephData.aSqRoot();
					//////////////////////////////////

					double A = emsEphemData.dAxis * 0.001;
					double n0 = sqrt( c_dGravitationConstant / A / A / A );
					emsEphemData.dN = n0 + emsEphemData.dDeltaN;
					//emsEphemData.dR1ME2 = ;
					//emsEphemData.dOmegaN = ;
					//emsEphemData.dODotN = ;
					bool timeCurrday = true;
					hr = ValidateGALephemerisPacket( &(emsEphemData), satid, widestr );



					if ( hr == EMS_OK )
					{
						EMSTLERECORD	tleRecord;
						memset( &tleRecord, 0, sizeof(tleRecord) );

						hr = CEMSTLEConvert::GPStoAccurateTLERecord( &tleRecord, 
												&emsEphemData, (satid - 400), true );

						//tleRecord.timeEffective = oT0e1;
						//oT0e1.AddSeconds( -1.0 * UTCConv.dtLeapSec() );
						//tleRecord.timeEpoch = oT0e1;

						if( m_pGpsProcessTLE )
						{
							tleRecord.fCoVarMatrix[0] = m_pGpsProcessTLE->GetOrbitSourceEnum( widestr );
							hr = m_pGpsProcessTLE->SetNewTLE( &tleRecord, EMSSCC_ValidateInstall );
						}
					}
				
				}
			}
		}
	}
}

void
EphemConsumer::TestEphem()
{
	std::string szFileContents;

	FILE* fp = _wfopen( ms_cwszLastRcvdFileName, L"r" );

	if( fp )
	{
		const long clBufSize = 256;
		char szBuf[ clBufSize + 1 ];

		memset( szBuf, 0, (clBufSize+1)*sizeof(char) );

		while( 0 != fread( szBuf, 1, clBufSize, fp ) )
		{
			szFileContents.append( szBuf );
			memset( szBuf, 0, (clBufSize+1)*sizeof(char) );
		}

		fclose( fp );

		_updateEphem( szFileContents );
	}
}

EMS_RESULT 
EphemConsumer::LogValidateError ( UINT satID,  std::wstring source, std::string errorMsg)
{
	EMS_RESULT hr = EMS_BAD_PARAM;

	CEMSLogMsgParam params;
	std::ostringstream str;

	str << errorMsg << " for Satid:" << satID << ",Source:" << CEMSConversionUtil::ConvertToString( source.c_str() ) << std::endl;
	params.Add( str.str().c_str() );

	CEMSLogHelper::LogInfoMsg( EMS_OM_EPHEMERIS_UPDATE_FAILURE, params  );

	return hr;
}

EMS_RESULT 
EphemConsumer::ValidateGALephemerisPacket(LPEMSEPHEMERISDATA lpEphemData, UINT satID,  std::wstring source)
{

	EMS_RESULT hr = EMS_BAD_PARAM;

	if ( lpEphemData )
	{
		BOOL bErrLogged = FALSE;
		
		// Validate GPS data packet
		bool iOK = true;

		int		nThreshold = 10000;		
		double	dThreshold = 10000.0;		
		
		//iOK &= ( lpEphemData->ulSatPRN < 33 );
		iOK &= ( lpEphemData->ulSatPRN <= 99 );

		
		iOK &= ( lpEphemData->ulSatPRN > 0 );

		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "Invalid PRN");
 			bErrLogged = TRUE;
		}

		iOK &= ( lpEphemData->dTimeCollection > 0.0 );
		iOK &= ( lpEphemData->nWeekNum > 0 );
		//if( !iOK && !bErrLogged )
		//{
		//	//log err
		//	LogValidateError( satID, source, "Weeknum invalid");
 	//		bErrLogged = TRUE;
		//}

		EMSTIME tGPS, tNOW;
		tGPS = CEMSGPSConvert::ConvertGPSTIMEtoEMSTIME( lpEphemData->dTOE, lpEphemData->nWeekNum );
		tNOW = CEMSSystemClock::GetTime();
		double dTimeDiff = double( tGPS.intTime - tNOW.intTime )*1e-9;

		iOK &= ( fabs( dTimeDiff ) < 86400 ); // Time must be within current day
		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "Time not within current day");
 			bErrLogged = TRUE;
		}
		iOK &= ( fabs( lpEphemData->dTOC ) < 1000000 );
		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "TOC greater than 1000000");
 			bErrLogged = TRUE;
		}
		
		iOK &= ( lpEphemData->dE > 0.0 );
		iOK &= ( lpEphemData->dE < 0.5 );  // Eccentricity close to circular orbit

		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "Eccentricity invalid");
 			bErrLogged = TRUE;
		}
		iOK &= ( lpEphemData->dSqrtA > 3162.3 ); // Semi-major axis greater than 10,000 km
		iOK &= ( lpEphemData->dSqrtA < 7000.0 ); // Semi-major axis greater than 49,000 km

		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "Semi-major axis invalid");
 			bErrLogged = TRUE;
		}

		iOK &= ( fabs(lpEphemData->dOmega) <= c_dTwoPI );
		iOK &= ( fabs(lpEphemData->dOmegaO) <= c_dTwoPI );
		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "dOmegaO invalid");
 			bErrLogged = TRUE;
		}

		iOK &= ( fabs(lpEphemData->dM0) <= c_dTwoPI );
		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "dM0 invalid");
 			bErrLogged = TRUE;
		}
		iOK &= ( lpEphemData->dIO <= c_dPI );
		iOK &= ( lpEphemData->dIO > 0.0 );

		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "dIO invalid");
 			bErrLogged = TRUE;
		}

		iOK &= ( fabs(lpEphemData->dN ) < 24.0/86400.0 );    // Period less than 24 hours
		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "dN Period less than 24 hours");
 			bErrLogged = TRUE;
		}

		iOK &= ( fabs(lpEphemData->dDeltaN) < 1.0/86400.0 );  // Change in period less than 1 hour
		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "dDeltaN Change in period less than 1 hour");
 			bErrLogged = TRUE;
		}

		iOK &= ( lpEphemData->cCodeL2 < nThreshold );

			
		iOK &= ( fabs(lpEphemData->dCRS ) < dThreshold );
		iOK &= ( fabs(lpEphemData->dUC  ) < dThreshold );
		iOK &= ( fabs(lpEphemData->dCUS ) < dThreshold );
		iOK &= ( fabs(lpEphemData->dCIC ) < dThreshold );
		iOK &= ( fabs(lpEphemData->dCIS ) < dThreshold );
		
		
		iOK &= ( lpEphemData->cCodeL2   < nThreshold );
		iOK &= ( lpEphemData->cL2PData  < nThreshold );
		iOK &= ( lpEphemData->cSVAccRaw < nThreshold );

		iOK &= ( fabs( lpEphemData->dTGD ) < dThreshold );
		iOK &= ( fabs( lpEphemData->dAF2 ) < dThreshold );
		iOK &= ( fabs( lpEphemData->dAF1 ) < dThreshold );
		iOK &= ( fabs( lpEphemData->dAF0 ) < dThreshold );
		iOK &= ( fabs( lpEphemData->dSVAcc ) < dThreshold );

		if( !iOK && !bErrLogged )
		{
			//log err
			LogValidateError( satID, source, "Ephemdata greater than threshold 10000");
 			bErrLogged = TRUE;
		}
		//iOK &= ( lpEphemData->cSVHealth < ??? );
		//iOK &= ( lpEphemData->nIODC < ??? );
		//iOK &= ( lpEphemData->cIODE	 < ??? );
		//iOK &= ( lpEphemData->cFitInterval < ??? );
		//iOK &= (fabs(lpEphemData->.dCrc  ) < ??? );
		//iOK &= (fabs(lpEphemData->dOmegaDot) < ??? );
		//iOK &= (fabs(lpEphemData->.dIDot) < ??? );
		//iOK &= (fabs(lpEphemData->.dAxis) < ??? );
		//iOK &= (fabs(lpEphemData->.dR1ME2 ) < ??? );
		//iOK &= (fabs(lpEphemData->.dOmegaN ) < ??? );
		//iOK &= (fabs(lpEphemData->.dODotN ) < ??? );

		if ( iOK )
			hr = EMS_OK;
	}

	return hr;
}

//---------------------------------------------------------------------------
