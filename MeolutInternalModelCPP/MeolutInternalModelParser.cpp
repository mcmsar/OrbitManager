/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "orbit.h"
#include "SAR_TOA_FOA_File_01.01.h"
#include "MeolutInternalModelParser.h"
#include "EphemerisMapper.h"
#include "Calib406Mapper.H"
#include "internalModelmsgs.h"
#include "emsexcpt.h"
#include "logmsgparam.h"
#include "convutility.h"


MeolutInternalModelParser::MeolutInternalModelParser()
{
}

MeolutInternalModelParser::~MeolutInternalModelParser()
{
}


Ephemeris*
MeolutInternalModelParser::parseEphemerisXML( const char* szInput )
{
	Ephemeris* pRet = NULL;

	std::string XMLString( szInput );

	if( !XMLString.empty() )
	{
		try
		{
			istringstream istr (XMLString);
			auto_ptr<orbit::EphemerisList> ephemerisList(orbit::ephemerisList(istr, xml_schema::flags::dont_validate));

			if( ephemerisList.get() )
			{
				orbit::EphemerisList::ephemeris_sequence sequence = ephemerisList.get()->ephemeris();
				if( !sequence.empty() )
				{
					auto_ptr<orbit::Ephemeris> temp( new orbit::Ephemeris(sequence.at(0)) );
					pRet = EMSEphemerisMapper::Map( temp );
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( TEXT("Ephemeris XML parsing") );
			param.Add( error.str().c_str() );
			throw CEMSException( MEOINTERNALMODEL_PARSING_FAILURE, param );

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( TEXT("Ephemeris") );
			param.Add( error.str().c_str() );
			throw CEMSException( MEOINTERNALMODEL_PARSE_SCHEMA_FAILURE, param );
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( TEXT("Ephemeris") );
			param.Add( ex.what() );
			throw CEMSException(MEOINTERNALMODEL_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}


list<Calib406*>
MeolutInternalModelParser::parseToaFoaXML( const char* szInput )
{
	list<Calib406*> oRet;

	std::string XMLString( szInput );

	if( !XMLString.empty() )
	{
		try
		{
			istringstream istr (XMLString);
			auto_ptr<packet_schema::TOA_FOA_LIST> toafoaList = packet_schema::TOA_FOA_LIST_( istr, xml_schema::flags::dont_validate );

			oRet = HGTCalib406Mapper::Map( toafoaList );
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( TEXT("ToaFoa XML parsing") );
			param.Add( error.str().c_str() );
			throw CEMSException( MEOINTERNALMODEL_PARSING_FAILURE, param );

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( TEXT("ToaFoa") );
			param.Add( error.str().c_str() );
			throw CEMSException( MEOINTERNALMODEL_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
//			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( TEXT("ToaFoa") );
			param.Add( ex.what() );
			throw CEMSException(MEOINTERNALMODEL_GENERAL_FAILURE, param);
		}
	}

	return oRet;
}
