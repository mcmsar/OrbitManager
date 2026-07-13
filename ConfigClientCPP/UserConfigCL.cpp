/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "UserConfigCL.h"

UserConfig::UserConfig()
{
}

UserConfig::UserConfig( const string& rszName, const string& rszPassword )
{
			SetName( rszName );
			SetPassword( rszPassword );
}

UserConfig::UserConfig( const UserConfig& x )
{
	m_szName = x.m_szName;
	m_szPassword = x.m_szPassword;
}

UserConfig::~UserConfig()
{
}