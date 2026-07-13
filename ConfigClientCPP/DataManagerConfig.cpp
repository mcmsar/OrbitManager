/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "DataManagerConfig.h"

DataManagerConfig::DataManagerConfig(): m_ulCheckPeriod(0), m_ulMinFreeDeskSpace(0)
{
}

DataManagerConfig::DataManagerConfig( const DataManagerConfig& x )
{
	m_szID = x.m_szID;
	m_ulCheckPeriod = x.m_ulCheckPeriod;
	m_szDBDrive = x.m_szDBDrive;
	m_szDBName = x.m_szDBName;
	m_szDirPath = x.m_szDirPath;
	m_ulMinFreeDeskSpace = x.m_ulMinFreeDeskSpace;
	m_lstDataSource = x.m_lstDataSource;
}

DataManagerConfig::~DataManagerConfig()
{
}