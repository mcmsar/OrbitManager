/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "WinServiceConfig.h"


WinServiceConfig::WinServiceConfig(): m_iPiriority(0) 
{
}

WinServiceConfig::WinServiceConfig( const WinServiceConfig& x )
{
	m_szID   = x.m_szID;
	m_szName = x.m_szName;
	m_szRestart = x.m_szRestart;

	m_iPiriority = x.m_iPiriority;
}
WinServiceConfig::~WinServiceConfig()
{
}

bool
WinServiceConfig::IsRestart()
{
	bool bRet = false;

	if( m_szRestart == "yes" )
	{
		bRet = true;
	}

	return bRet;
}

WinServicesConfig::WinServicesConfig(): m_fCheckPeriod(0.0)
{
}

WinServicesConfig::WinServicesConfig( const WinServicesConfig& x )
{
	m_szID = x.m_szID;
	m_fCheckPeriod = x.m_fCheckPeriod;
	m_szVersion = x.m_szVersion;
	m_lstWinServices = x.m_lstWinServices;
}

WinServicesConfig::~WinServicesConfig()
{
}

bool
WinServicesConfig::GetSericeById( const string& cszServID, WinServiceConfig& roWinSrvConfg )
{
	bool bRet = false;

	if( !m_lstWinServices.empty() )
	{
		list<WinServiceConfig>::iterator Iter;

		for( Iter = m_lstWinServices.begin(); Iter != m_lstWinServices.end(); Iter++ )
		{
			if( (*Iter).GetID() == cszServID )
			{
				bRet = true;
				roWinSrvConfg = (*Iter);
				break;
			}
		}
	}

	return bRet;
}
