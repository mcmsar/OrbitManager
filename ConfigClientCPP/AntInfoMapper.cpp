/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "AntInfoMapper.h"


list<EMSAntennaConfig*> 
EMSAntennaInfoMapper::Map( const auto_ptr<meoconfig::antennas> pAntsConfig )
{
	list<EMSAntennaConfig*> lstEMSAntennaConfigList;

	meoconfig::antennas* ants = pAntsConfig.get();

	EMSAntennaConfig* pEMSAntennaConfig = NULL;

	if( ants )
	{
		try
		{
			meoconfig::antennas::antenna_sequence seqMap = ants->antenna();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::antenna> atennaConfig( new meoconfig::antenna(seqMap.at(i)) );
				pEMSAntennaConfig = Map( atennaConfig  );
				lstEMSAntennaConfigList.push_back( pEMSAntennaConfig );
				pEMSAntennaConfig = NULL;
			}
		}
		catch( ... )
		{
			if( pEMSAntennaConfig )
			{
				delete pEMSAntennaConfig;
				pEMSAntennaConfig = NULL;
			}

			while( !lstEMSAntennaConfigList.empty() )
			{
				pEMSAntennaConfig = lstEMSAntennaConfigList.front();
				delete pEMSAntennaConfig;
				pEMSAntennaConfig = NULL;
				lstEMSAntennaConfigList.pop_front();
			}
		}
	}

	return lstEMSAntennaConfigList;
}

EMSAntennaConfig*
EMSAntennaInfoMapper::Map( const auto_ptr<meoconfig::antenna> pEMSAntennaConfig )
{
	EMSAntennaConfig* pRet = NULL;

	meoconfig::antennas::antenna_type* antData = pEMSAntennaConfig.get();
	
	if( antData )
	{
		pRet = new EMSAntennaConfig();

		pRet->SetID( antData->id().c_str() );
		pRet->SetAntID( antData->antid() );
		pRet->SetStatusCheckIntvl( antData->antenna_status_check_interval() );

		meoconfig::antenna::info_ant_type antInfo = antData->info_ant();
		pRet->SetType( antInfo.type().c_str() );
		pRet->SetDescription( antInfo.description().c_str() );

		meoconfig::antenna::location_type antLcn = antData->location();
		pRet->SetLatitude( antLcn.latitude() );
		pRet->SetLongitude( antLcn.longitude() );
		pRet->SetAltitude( antLcn.altitude() );

		meoconfig::antenna::point_type pnt = antData->point();
		pRet->SetMinEl( pnt.el_min() );
		pRet->SetMaxEl( pnt.el_max() );
		pRet->SetMinAz( pnt.az_min() );
		pRet->SetMaxAz( pnt.az_max() );

		std::stringstream osStr;
		antenna_controller_( osStr, pEMSAntennaConfig->antenna_controller() );
		pRet->SetAntControllerXMLConfig( osStr.str() );

		if( antData->satellites().present() )
		{
			list<ULONG> lstSats;
			meoconfig::antenna::satellites_type satellites = antData->satellites().get();
			for( int i = 0; i < satellites.satellite().size(); i++ )
			{
				meoconfig::satellites::satellite_type sat = satellites.satellite().at(i);
				ULONG ulSat = strtoul( sat.id().c_str(), 0, 10 );
				lstSats.push_back(ulSat);
			}
			pRet->SetSatellites(lstSats);
		}
	}

	return pRet;
}
