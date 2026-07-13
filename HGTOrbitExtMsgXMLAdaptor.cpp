/*******************************************************************************
*	Copyright (c) 2016 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/
#include "HGTOrbitExtMsgXMLAdaptor.h"
#include "LogHelper.h"
#include "logmsgparam.h"
#include "messages.h"



CHGTOrbitExtMsgXMLAdaptor::CHGTOrbitExtMsgXMLAdaptor()
{
}

CHGTOrbitExtMsgXMLAdaptor::CHGTOrbitExtMsgXMLAdaptor( const CHGTOrbitExtMsgXMLAdaptor& x )
{
}

CHGTOrbitExtMsgXMLAdaptor::~CHGTOrbitExtMsgXMLAdaptor()
{
}

string
CHGTOrbitExtMsgXMLAdaptor::GetOrbitExtMsgXMLString(list<HGTMEOORBITVECTOR>& lstOrbitVector)
{
	string	retXML;

	try
	{
		::orbitExtMsg::MeoOrbitList orbitList;
		::orbitExtMsg::MeoOrbitList::meoOrbit_sequence orbitExtMsges = orbitList.meoOrbit();
		orbitExtMsges.clear();

		if(!lstOrbitVector.empty())
		{
			std::list<HGTMEOORBITVECTOR>::iterator iter;
			for ( iter = lstOrbitVector.begin(); iter != lstOrbitVector.end(); iter++ )
			{
				::xml_schema::date_time dateTime( iter->tmfldsDate.nYear,
												   iter->tmfldsDate.nMonth,
												   iter->tmfldsDate.nDay,
												   iter->tmfldsDate.nHour,
												   iter->tmfldsDate.nMinute,
												   iter->tmfldsDate.nSecond );
				::orbitExtMsg::TimeStamp timeStamp( dateTime );
				::orbitExtMsg::SatIdentifier satId( int(iter->ulSatID) );
				::orbitExtMsg::OrbitNumber orbitNbr( int(iter->ulOrbNum) );
				::orbitExtMsg::VectorPos posVector( iter->vectorPosVel.radius.dX,
										    iter->vectorPosVel.radius.dY,
											iter->vectorPosVel.radius.dZ );
				::orbitExtMsg::VectorVel velVector( iter->vectorPosVel.velocity.dX,
											iter->vectorPosVel.velocity.dY,
											iter->vectorPosVel.velocity.dZ );
				::orbitExtMsg::MeoVectorPosVel vectorPosVel( posVector, velVector );

				::orbitExtMsg::MeoOrbit  orbitVector( vectorPosVel, satId, timeStamp, orbitNbr );

				orbitExtMsges.push_back( orbitVector );
					
			}
			
			orbitList.meoOrbit(orbitExtMsges);
		}

		std::stringstream osStringOrbitExtMsgOutput;
		::orbitExtMsg::meoOrbitList( osStringOrbitExtMsgOutput, orbitList,
								::xml_schema::namespace_infomap(), "UTF-8", xml_schema::flags::dont_initialize );
		
		retXML = osStringOrbitExtMsgOutput.str();

	}
	catch( const xml_schema::serialization& e )
	{
		std::stringstream error;
		error << e << endl;

		CEMSLogMsgParam param;
		param.Add( error.str().c_str() );
		CEMSLogHelper::LogInfoMsg( EMS_OM_ORBITEXT_SERIALIZATION_FAILURE, param );
	}
	catch( const xml_schema::exception& e )
	{
		std::stringstream error;
		error << e << endl;

		CEMSLogMsgParam param;
		param.Add( error.str().c_str() );
		CEMSLogHelper::LogInfoMsg( EMS_OM_ORBITEXT_SERIALIZATION_FAILURE, param );
	}
	catch( std::exception ex )
	{
		CEMSLogMsgParam param;
		param.Add( ex.what() );
		CEMSLogHelper::LogInfoMsg( EMS_OM_ORBITEXT_SERIALIZATION_FAILURE, param );
	}
	catch( ... )
	{
		CEMSLogMsgParam param;
		param.Add( "Unknown exception." );
		CEMSLogHelper::LogInfoMsg( EMS_OM_ORBITEXT_SERIALIZATION_FAILURE, param );
		throw;
	}

	return retXML;
}

