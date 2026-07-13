/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "CountryCodeConfig.h"

CountryCodeConfig::CountryCodeConfig()
{
}

CountryCodeConfig::CountryCodeConfig( const CountryCodeConfig& x )
{
	m_szID = x.m_szID;
	m_szName = x.m_szName;
	m_szShortName = x.m_szShortName;
}

CountryCodeConfig::~CountryCodeConfig()
{
}