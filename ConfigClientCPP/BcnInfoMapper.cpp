/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "BcnInfoMapper.h"


list<BeaconConfig*> 
EMSBeaconInfoMapper::Map( const auto_ptr<meoconfig::beas> pBeasConfig )
{
	list<BeaconConfig*> lstBeaconConfigList;

	meoconfig::beas* beas = pBeasConfig.get();

	BeaconConfig* pBeaconConfig = NULL;

	if( beas )
	{
		try
		{
			meoconfig::beas::bea_sequence seqMap = beas->bea();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::bea> beaconConfig( new meoconfig::bea(seqMap.at(i)) );
				pBeaconConfig = Map( beaconConfig  );
				lstBeaconConfigList.push_back( pBeaconConfig );
				pBeaconConfig = NULL;
			}
		}
		catch( ... )
		{
			if( pBeaconConfig )
			{
				delete pBeaconConfig;
				pBeaconConfig = NULL;
			}

			while( !lstBeaconConfigList.empty() )
			{
				pBeaconConfig = lstBeaconConfigList.front();
				delete pBeaconConfig;
				pBeaconConfig = NULL;
				lstBeaconConfigList.pop_front();
			}
		}
	}

	return lstBeaconConfigList;
}

BeaconConfig*
EMSBeaconInfoMapper::Map( const auto_ptr<meoconfig::bea> pBeaconConfig )
{
	BeaconConfig* pRet = NULL;

	meoconfig::beas::bea_type* beaData = pBeaconConfig.get();
	
	if( beaData )
	{
		pRet = new BeaconConfig();

		pRet->SetID( beaData->id().c_str() );

		meoconfig::bea::bea_info_type beaInfo = beaData->bea_info();
		pRet->SetType( beaInfo.type().c_str() );
		pRet->SetName( beaInfo.name().c_str() );
		pRet->SetBeaconMsg( beaInfo.message().c_str() );

		meoconfig::bea::location_type beaLcn = beaData->location();
		pRet->SetLatitude( beaLcn.latitude() );
		pRet->SetLongitude( beaLcn.longitude() );
		pRet->SetAltitude( beaLcn.altitude() );

		meoconfig::bea::signal_bea_type beaSignal = beaData->signal_bea();
		pRet->SetModeIndex( beaSignal.mod_index() );
		pRet->SetPower( beaSignal.power() );
		pRet->SetFrequency( beaSignal.frequency() );
		pRet->SetRepRate( beaSignal.reprate() );
		pRet->SetBitRate( (long)beaSignal.bitrate() );
		pRet->SetExpectedTime( beaSignal.expected_time() );

		meoconfig::bea::flags_type beaFlags = beaData->flags();
		pRet->SetActiveFlag( beaFlags.active() );
		pRet->SetOrbitFlag( beaFlags.orbit() );
		pRet->SetTOAFlag( beaFlags.toa() );
		pRet->SetFOAFlag( beaFlags.foa() );
		pRet->SetMCCSuppressFlag( beaFlags.mcc_suppress() );
		pRet->SetMCCSuppressBcnAdvisoryFlag( beaFlags.mcc_suppress_bcn_advisory() );
		pRet->SetQMSFlag( beaFlags.qms() );
	}

	return pRet;
}
