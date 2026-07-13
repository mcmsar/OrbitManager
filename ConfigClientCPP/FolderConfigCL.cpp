/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "FolderConfigCL.h"

FolderConfig::FolderConfig()
{
}

FolderConfig::FolderConfig( const string& rszFolderData, const string& rszFolderIndex, const string& rszFolderPath )
{
	SetFolderData( rszFolderData );
	SetFolderIndex( rszFolderIndex );
	SetFolderPath( rszFolderPath );
}

FolderConfig::FolderConfig( const FolderConfig& x )
{
	m_szFolderData = x.m_szFolderData;
	m_szFolderIndex = x.m_szFolderIndex;
	m_szFolderPath = x.m_szFolderPath;
}

FolderConfig::~FolderConfig()
{
}