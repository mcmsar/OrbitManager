/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "KeyValueConfig.h"


KeyValueItem::KeyValueItem(): m_dValue(0.0) 
{
}

KeyValueItem::KeyValueItem( const KeyValueItem& x )
{
	m_szID   = x.m_szID;
	m_szDescription = x.m_szDescription;
	m_dValue = x.m_dValue;
}
KeyValueItem::~KeyValueItem()
{
}

//
//KeyValueItemsConfig::KeyValueItemsConfig()
//{
//}
//
//KeyValueItemsConfig::KeyValueItemsConfig( const KeyValueItemsConfig& x )
//{
//	m_lstWinServices = x.m_lstWinServices;
//}
//
//KeyValueItemsConfig::~KeyValueItemsConfig()
//{
//}
//
//bool
//WinServicesConfig::GetSericeById( const string& cszServID, WinServiceConfig& roWinSrvConfg )
//{
//	bool bRet = false;
//
//	if( !m_lstWinServices.empty() )
//	{
//		list<WinServiceConfig>::iterator Iter;
//
//		for( Iter = m_lstWinServices.begin(); Iter != m_lstWinServices.end(); Iter++ )
//		{
//			if( (*Iter).GetID() == cszServID )
//			{
//				bRet = true;
//				roWinSrvConfg = (*Iter);
//				break;
//			}
//		}
//	}
//
//	return bRet;
//}
