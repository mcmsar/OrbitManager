/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "WinServicesMapper.h"

WinServicesConfig*
EMSWinServicesMapper::Map( const auto_ptr<meoconfig::services>& winSrvConfig )
{
	WinServicesConfig* pRet = NULL;

	if( winSrvConfig.get() )
	{
		pRet = new WinServicesConfig();
		if( pRet )
		{
			pRet->SetID( winSrvConfig.get()->id() );
			pRet->SetCheckPeriod( winSrvConfig.get()->check_period() );
			pRet->SetVersion( winSrvConfig.get()->version() );

			{
				list<WinServiceConfig> lstWinSrvcs;
				meoconfig::services::service_sequence winSrvcSeq = winSrvConfig.get()->service(); 
				
				for( int i = 0; i < winSrvcSeq.size(); i++ )
				{
					WinServiceConfig oWinSrvConfig;
					meoconfig::services::service_type winSrvc = winSrvcSeq.at(i);

					oWinSrvConfig.SetID( winSrvc.id() );
					oWinSrvConfig.SetName( winSrvc.name() );
					oWinSrvConfig.SetRestart( winSrvc.restart() );
					oWinSrvConfig.SetPiriority( winSrvc.priority() );
					lstWinSrvcs.push_back( oWinSrvConfig );
				}

				pRet->SetWinServices( lstWinSrvcs );
			}
		}
	}

	return pRet;
}
