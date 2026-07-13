/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "FPorbConfigCL.h"

FPorbConfig::FPorbConfig()
{
}

FPorbConfig::FPorbConfig( const string& rszFPorbURL, const UserConfig rszFPorbUser )
{
	SetFPorbURL( rszFPorbURL );
	SetFPorbUser( rszFPorbUser );
}

FPorbConfig::FPorbConfig( const FPorbConfig& x )
{
	m_szFPorbURL = x.m_szFPorbURL;
	m_szFPorbUser = x.m_szFPorbUser;
}

FPorbConfig::~FPorbConfig()
{
}

