/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "SAR_TOA_FOA_File_01.01.h"
#include "Calib406Mapper.h"
#include "sitfield.h"
#include "CALIB406.H"
#include "convutility.h"
#include "uniquetimeprovider.h"

const double c_dMF70Default = 99999.999;		// Default Freq Offset
const double c_dMF70Override = 0.0;			//

list<Calib406*> 
HGTCalib406Mapper::Map( const auto_ptr<packet_schema::TOA_FOA_LIST> pToaFoaList )
{
	list<Calib406*> lstToaFoaList;

	packet_schema::TOA_FOA_LIST* toafoaList = pToaFoaList.get();

	Calib406* pCalib406 = NULL;

	if( toafoaList )
	{
		try
		{
			packet_schema::TOA_FOA_LIST::TOA_FOA_DATA_sequence seqMap = toafoaList->TOA_FOA_DATA();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<packet_schema::TOA_FOA_DATA> toafoaData( new packet_schema::TOA_FOA_DATA(seqMap.at(i)) );
				pCalib406 = Map( toafoaData  );
				lstToaFoaList.push_back( pCalib406 );
				pCalib406 = NULL;
			}
		}
		catch( ... )
		{
			if( pCalib406 )
			{
				delete pCalib406;
				pCalib406 = NULL;
			}

			while( !lstToaFoaList.empty() )
			{
				pCalib406 = lstToaFoaList.front();
				delete pCalib406;
				pCalib406 = NULL;
				lstToaFoaList.pop_front();
			}
			throw;
		}
	}

	return lstToaFoaList;
}

Calib406*
HGTCalib406Mapper::Map( const auto_ptr<packet_schema::TOA_FOA_DATA> pToaFoaData )
{
	EMS_RESULT hr = EMS_OK;
	Calib406* pRet = NULL;
	CEMSSitMsgField sitField;

	packet_schema::TOA_FOA_LIST::TOA_FOA_DATA_type* toafoaData = pToaFoaData.get();
	
	if( toafoaData )
	{
		pRet = new Calib406();

		pRet->SetTime( CEMSUniqueTimeProvider::GetInstance()->GetTime() );
		pRet->SetType( EMSCALIBTYPE_406_SARR );
		pRet->SetSatId( unsigned long( toafoaData->MF6() ) );
		pRet->SetLutId( unsigned long( toafoaData->MF11() ) );
		pRet->SetAntennaId( WORD( toafoaData->MF71() ) );

		INT64 i64BeaconId = CEMSConversionUtil::ConvertHexStringToInt64( toafoaData->MF22().c_str() );
		pRet->SetBeaconID( i64BeaconId );

// Below decoding of MF77 as if it were MF82 is residual from a discrepancy in the initial definition
// of the message fields.  Beacon Message was proposed to be MF82 and Altitude (for alert messages) MF77.
// These two field names have since been swapped.					
		BYTE cBeaconMsg[ 18 ];

		hr = sitField.GetMF82( toafoaData->MF77().c_str(), cBeaconMsg );
		pRet->SetBeaconMsg( cBeaconMsg );

		EMSTIME timeMsg;
		hr = sitField.GetMF67Ex( toafoaData->MF67().c_str(), &timeMsg );
		pRet->SetTimeMsg( timeMsg );

		pRet->SetFrequency( toafoaData->MF68() );
		pRet->SetTimeOffset( INT64(toafoaData->MF69() * 10e9) );
		double dFreOffset = CEMSConversionUtil::ConvertToDouble( toafoaData->MF70().c_str() );
		pRet->SetFreqOffset( dFreOffset );

		DWORD dwResolutionFlags = 0;
		if ( c_dMF70Default == dFreOffset )
		{
			dwResolutionFlags |= EMS_C406RF_FREQRES_LOW;
			pRet->SetFreqOffset( c_dMF70Override );
		}
		pRet->SetResolutionFlags( dwResolutionFlags );

		pRet->SetCarrierPower( toafoaData->MF72() );
		pRet->SetBitRate( toafoaData->MF73() );

		WORD wFlags = 0;
		if( toafoaData->MF74().present() )
			hr = sitField.GetMF76Ex( toafoaData->MF74().get().c_str(), &wFlags );
		
		pRet->SetDataFlags( _MEOFlagsToDataFlags( wFlags ) );

		double dX, dY, dZ;
		EMSVECTORD  vector;

		dX = dY = dZ = 0.0;
		sitField.GetMF75A( toafoaData->MF75().c_str(), dX, dY, dZ );
		vector.dX = dX;
		vector.dY = dY;
		vector.dZ = dZ;
		pRet->SetRadiusCoord( vector );

		dX = dY = dZ = 0.0;
		sitField.GetMF76A( toafoaData->MF76().c_str(), dX, dY, dZ );
		vector.dX = dX;
		vector.dY = dY;
		vector.dZ = dZ;
		pRet->SetVelocityCoord( vector );

	}

	return pRet;
}


DWORD HGTCalib406Mapper::_MEOFlagsToDataFlags( WORD wMEOFlags )
{
	DWORD dwDataFlags = 0;

	if ( wMEOFlags & 0x0001 ) dwDataFlags |= EMS_C406DF_FLAG_01;
	if ( wMEOFlags & 0x0002 ) dwDataFlags |= EMS_C406DF_FLAG_02;
	if ( wMEOFlags & 0x0004 ) dwDataFlags |= EMS_C406DF_FLAG_03;
	if ( wMEOFlags & 0x0008 ) dwDataFlags |= EMS_C406DF_FLAG_04;
	if ( wMEOFlags & 0x0010 ) dwDataFlags |= EMS_C406DF_FLAG_05;
	if ( wMEOFlags & 0x0020 ) dwDataFlags |= EMS_C406DF_FLAG_06;
	if ( wMEOFlags & 0x0040 ) dwDataFlags |= EMS_C406DF_FLAG_07;
	if ( wMEOFlags & 0x0080 ) dwDataFlags |= EMS_C406DF_FLAG_08;
	if ( wMEOFlags & 0x0100 ) dwDataFlags |= EMS_C406DF_FLAG_09;
	if ( wMEOFlags & 0x0200 ) dwDataFlags |= EMS_C406DF_FLAG_10;
	if ( wMEOFlags & 0x0400 ) dwDataFlags |= EMS_C406DF_FLAG_11;
	if ( wMEOFlags & 0x0800 ) dwDataFlags |= EMS_C406DF_FLAG_12;
	if ( wMEOFlags & 0x1000 ) dwDataFlags |= EMS_C406DF_FLAG_13;
	if ( wMEOFlags & 0x2000 ) dwDataFlags |= EMS_C406DF_FLAG_14;
	if ( wMEOFlags & 0x4000 ) dwDataFlags |= EMS_C406DF_FLAG_15;
	if ( wMEOFlags & 0x8000 ) dwDataFlags |= EMS_C406DF_FLAG_16;

	return dwDataFlags;
}

