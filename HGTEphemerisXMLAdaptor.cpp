/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

#include "HGTEphemerisXMLAdaptor.h"
#include "LogHelper.h"
#include "logmsgparam.h"
#include "messages.h"

const double c_dNanoSecondInSecond = 1000000000.0;


CHGTEphemerisXMLAdaptor::CHGTEphemerisXMLAdaptor()
{
}

CHGTEphemerisXMLAdaptor::CHGTEphemerisXMLAdaptor( const CHGTEphemerisXMLAdaptor& x )
{
}

CHGTEphemerisXMLAdaptor::~CHGTEphemerisXMLAdaptor()
{
}

string
CHGTEphemerisXMLAdaptor::GetEphemerisXMLString( const ULONG culRecs,
												const EMSSCALEDEPHEMERISDATAEX caEphemeris[  ] )
{
	string	retXML;

	try
	{
		::orbit::EphemerisList ephemList;
		::orbit::EphemerisList::ephemeris_sequence ephemerises = ephemList.ephemeris();
		ephemerises.clear();

		for ( ULONG i = 0; i < culRecs; i++ )
		{
			::common::SatIdentifier satId( caEphemeris[i].ulSatID );
			::orbit::UTCConversion utcConv( 0, 0, 0, 0, 0, 0, 0, 0 );

			long lExt1;
			switch( caEphemeris[i].constellation ) 
			{
				case EMS_CONSTELLATION_DASS:
					lExt1 = caEphemeris[i].baseData.nIODC;
					break;

				case EMS_CONSTELLATION_GALILEO:
					lExt1 = caEphemeris[i].baseData.cIODE;
					break;
			}
	
			::orbit::Ephemeris ephemerisType( utcConv, satId, caEphemeris[i].baseData.i64M0,
											  caEphemeris[i].baseData.i64DeltaN, caEphemeris[i].baseData.i64E,
											  caEphemeris[i].baseData.i64SqrtA, caEphemeris[i].baseData.i64OmegaO,
											  caEphemeris[i].baseData.i64IO, caEphemeris[i].baseData.i64Omega,
											  caEphemeris[i].baseData.i64OmegaDot, caEphemeris[i].baseData.i64IDot,
											  caEphemeris[i].baseData.i64UC, caEphemeris[i].baseData.i64CUS,
											  caEphemeris[i].baseData.i64CRC, caEphemeris[i].baseData.i64CRS,
											  caEphemeris[i].baseData.i64CIC, caEphemeris[i].baseData.i64CIS,
											  caEphemeris[i].baseData.ulTOE, caEphemeris[i].baseData.nWeekNum, lExt1 );

			ephemerises.push_back( ephemerisType );
		}

		ephemList.ephemeris( ephemerises );

		std::stringstream osStringEphemerisOutput;
		orbit::ephemerisList( osStringEphemerisOutput, ephemList,
							  ::xml_schema::namespace_infomap (), "UTF-8", xml_schema::flags::dont_initialize );

		retXML = osStringEphemerisOutput.str();

	}
	catch( const xml_schema::serialization& e )
	{
		std::stringstream error;
		error << e << endl;

		CEMSLogMsgParam param;
		param.Add( error.str().c_str() );
		CEMSLogHelper::LogInfoMsg( EMS_OM_EPHEMERIS_SERIALIZATION_FAILURE, param );
	}
	catch( const xml_schema::exception& e )
	{
		std::stringstream error;
		error << e << endl;

		CEMSLogMsgParam param;
		param.Add( error.str().c_str() );
		CEMSLogHelper::LogInfoMsg( EMS_OM_EPHEMERIS_SERIALIZATION_FAILURE, param );
	}
	catch( std::exception ex )
	{
		CEMSLogMsgParam param;
		param.Add( ex.what() );
		CEMSLogHelper::LogInfoMsg( EMS_OM_EPHEMERIS_SERIALIZATION_FAILURE, param );
	}
	catch( ... )
	{
		CEMSLogMsgParam param;
		param.Add( "Unknown exception." );
		CEMSLogHelper::LogInfoMsg( EMS_OM_EPHEMERIS_SERIALIZATION_FAILURE, param );
		throw;
	}

	return retXML;
}

