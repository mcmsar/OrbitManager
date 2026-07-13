/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "meomodel.h"
#include "WebServiceConfigCL.h"

WebServiceConfig::WebServiceConfig()
{
}

WebServiceConfig::WebServiceConfig( const string& rszWSHost, const string& rszWSPortID, const long rlWSBacklog, const bool rbWSAuthenticate, const string& rszWSUsersFile,
			              const string& rszWS_ssl_keyfile, const string& rszWS_ssl_cafile, const string& rszWS_ssl_password, const bool rbWS_use_ssl,
						  const string& rszWS_classid, const string& rszWSname )
{
	SetWSHost(rszWSHost);
	SetWSPortID(rszWSPortID);
	SetWSBacklog(rlWSBacklog);
	SetWSAuthenticate(rbWSAuthenticate);
	SetWSUsersFile(rszWSUsersFile);
	SetWS_ssl_keyfile(rszWS_ssl_keyfile);
	SetWS_ssl_cafile(rszWS_ssl_cafile);
	SetWS_ssl_password(rszWS_ssl_password);
	SetWS_use_ssl(rbWS_use_ssl);
	SetWS_classid(rszWS_classid);
	SetWSname(rszWSname);
}

WebServiceConfig::WebServiceConfig( const WebServiceConfig& x )
{
	m_szWSHost = x.m_szWSHost;
	m_szWSPortID = x.m_szWSPortID;
	m_lWSBacklog = x.m_lWSBacklog;
	m_bWSAuthenticate = x.m_bWSAuthenticate;
	m_szWSUsersFile = x.m_szWSUsersFile;
	m_szWS_ssl_keyfile = x.m_szWS_ssl_keyfile;
	m_szWS_ssl_cafile = x.m_szWS_ssl_cafile;
	m_szWS_ssl_password = x.m_szWS_ssl_password;
	m_bWS_use_ssl = x.m_bWS_use_ssl;
	m_szWS_classid = x.m_szWS_classid;
	m_szWSname = x.m_szWSname;
}

WebServiceConfig::~WebServiceConfig()
{
}