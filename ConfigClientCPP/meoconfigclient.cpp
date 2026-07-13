/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meoconfigclient.h"

#include <Poco/Net/HTTPClientSession.h>
#include <Poco/Net/HTTPRequest.h>
#include <Poco/Net/HTTPResponse.h>
#include <Poco/Net/HTMLForm.h>
#include <Poco/StreamCopier.h>

#include "emsexcpt.h"
#include "configclientmsgs.h"

using namespace Poco::Net;
using namespace Poco;

MEOConfigClient::MEOConfigClient() : m_iPortNum(0)
{
	m_HostName = CCBootstrap::GetConfigServerHost();
	m_iPortNum = CCBootstrap::GetConfigServerPort();
}

MEOConfigClient::MEOConfigClient( const std::string& hostName, const int ciPortNum ) : m_HostName(hostName), m_iPortNum(ciPortNum)
{
}

MEOConfigClient::MEOConfigClient( const MEOConfigClient& x ) : m_HostName(x.m_HostName), m_iPortNum(x.m_iPortNum)
{
}

MEOConfigClient::~MEOConfigClient()
{
}

std::string MEOConfigClient::DoGetRequest( const std::string& url, std::map<std::string,std::string> paramList )
{
	std::string ret;

	try
	{
		HTTPClientSession s(m_HostName, m_iPortNum); 

		//s.setProxy("localhost", srv.port()); 

		HTTPRequest request(HTTPRequest::HTTP_GET, url); 
	
		if( !paramList.empty() )
		{
			HTMLForm form; 

			std::map<std::string,std::string>::const_iterator cIt = paramList.begin();

			while( cIt != paramList.end() )
			{
				form.add(cIt->first, cIt->second); 
			}
		
			form.prepareSubmit(request); 
		}

		s.sendRequest(request); 

		HTTPResponse response; 
		std::istream& rs = s.receiveResponse(response); 

		HTTPResponse::HTTPStatus status = response.getStatus();
		if( HTTPResponse::HTTP_OK == status )
		{
			StreamCopier::copyToString(rs,ret);
		}
		else
		{
			switch( status )
			{
				case HTTPResponse::HTTP_NO_CONTENT:
					// ignore for this/these.
					break;
				default:
					CEMSLogMsgParam param;
					param.Add( response.getStatus() );
					param.Add( response.getReasonForStatus(status).c_str() );

					throw CEMSException( CONFGCLI_HTTPGET_FAIL, param );
			}
		}
	}
	catch( CEMSException& ex )
	{
		throw ex;
	}
	catch( ... )
	{
		// catching other exception always return empty message/error codes.
		CEMSLogMsgParam param;
		param.Add( m_HostName.c_str() );
		param.Add( m_iPortNum );
		param.Add( url.c_str() );

		throw CEMSException( CONFGCLI_HTTPGET_FAIL_NO_RESPONSE, param );
	}

	return ret;
}