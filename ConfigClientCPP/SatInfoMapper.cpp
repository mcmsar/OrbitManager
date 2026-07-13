/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "SatInfoMapper.h"


list<SatConfig*> 
EMSSatInfoMapper::Map( const auto_ptr<meoconfig::sats> pSatsConfig )
{
	list<SatConfig*> lstSatConfigList;

	meoconfig::sats* sats = pSatsConfig.get();

	SatConfig* pSatConfig = NULL;

	if( sats )
	{
		try
		{
			meoconfig::sats::sat_sequence seqMap = sats->sat();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::sat> satConfig( new meoconfig::sat(seqMap.at(i)) );
				pSatConfig = Map( satConfig  );
				lstSatConfigList.push_back( pSatConfig );
				pSatConfig = NULL;
			}
		}
		catch( ... )
		{
			if( pSatConfig )
			{
				delete pSatConfig;
				pSatConfig = NULL;
			}

			while( !lstSatConfigList.empty() )
			{
				pSatConfig = lstSatConfigList.front();
				delete pSatConfig;
				pSatConfig = NULL;
				lstSatConfigList.pop_front();
			}
		}
	}

	return lstSatConfigList;
}

SatConfig*
EMSSatInfoMapper::Map( const auto_ptr<meoconfig::sat> pSatConfig )
{
	SatConfig* pRet = NULL;

	meoconfig::sats::sat_type* satData = pSatConfig.get();
	
	if( satData )
	{
		pRet = new SatConfig();

		long lID = atol( satData->id().c_str() );
		pRet->SetSatID( lID );

		meoconfig::sat::info_sat_type infoSat = satData->info_sat();
		pRet->SetNoradID( (long)infoSat.noradid() );
		pRet->SetConstellation( infoSat.constellation().c_str() );
		pRet->SetVersion( (long)infoSat.version() );
		pRet->SetName( infoSat.name().c_str() );
		pRet->SetSlot( (long)infoSat.slot() );
		pRet->SetChannel( (long)infoSat.channel() );
		pRet->SetLaunch( (long)infoSat.launch() );

		meoconfig::sat::signal_sat_type satSignal = satData->signal_sat();
		pRet->SetPhaseMod( satSignal.phase_mod() );
		pRet->SetInversion( satSignal.inversion() );
		pRet->SetPolarization( satSignal.polarization().c_str() );
		pRet->SetBandwidth( (long)satSignal.bandwidth() );
		pRet->SetDLFrequency( satSignal.dl_frequency() );
		pRet->SetDLFrequencyVar( satSignal.dl_frequency_var() );
		pRet->SetGroupDelay( satSignal.group_delay() );
		pRet->SetGroupDelayVar( satSignal.group_delay_var() );
		
		meoconfig::sat::process_type proType = satData->process();
		pRet->SetBBFrequency( (long)proType.bb_frequency() );
		pRet->SetStartFrequency( (long)proType.start_frequency() );
		pRet->SetStopFrequency( (long)proType.stop_frequency() );
		pRet->SetCentreFreq406( (double)proType.centre_freq_406() );

        meoconfig::sat::orbit_type orbitType = satData->orbit();
		pRet->SetPriority( (long)orbitType.priority() );
		pRet->SetPositionThreshold( (double)orbitType.position_threshold() );
		pRet->SetVelocityThreshold( (double)orbitType.velocity_threshold() );
	}

	return pRet;
}
