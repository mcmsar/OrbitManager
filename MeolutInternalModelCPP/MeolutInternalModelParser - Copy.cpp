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
#include "rawSGBData.h"
#include "HexUtilis.h"
#include "uniquetimeprovider.h"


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


SGBCSVDATA MeolutInternalModelParser::parseSGBRawDataXML( const char* szInput )
{
	SGBCSVDATA ret ;

	std::string XMLString( szInput );

	if( !XMLString.empty() )
	{
		try
		{
			istringstream istr (XMLString);
			::xml_schema::flags f= xml_schema::flags::dont_validate;
			//auto_ptr<orbit::EphemerisList> ephemerisList(orbit::ephemerisList(istr, xml_schema::flags::dont_validate));
						::std::auto_ptr< ::rawLocation::RawSGBDataList >  rawList = ::rawLocation::rawSGBDataList( istr, xml_schema::flags::dont_validate );

			//(rawLocation::RawSGBDataList(istr, xml_schema::flags::dont_validate));


			if( rawList.get() )
			{
				rawLocation::RawSGBDataList::SGBData_sequence sequence = rawList.get()->SGBData();
				if( !sequence.empty() )
				{
					//auto_ptr<rawLocation::RawSGBData> temp( new rawLocation::RawSGBData(sequence.at(0)) );
					rawLocation::RawSGBData temp( rawLocation::RawSGBData(sequence.at(0)) );
					ret.timestamp = ( CEMSUniqueTimeProvider::GetInstance()->GetTime().intTime );
					INT64 temp1 = 0;
					temp1 = temp.RecordedTimestamp().year();
					temp1 = temp.RecordedTimestamp().month();
					temp1 = temp.RecordedTimestamp().day();
					temp1 = temp.RecordedTimestamp().hours();
					temp1 = temp.RecordedTimestamp().minutes();
					temp1 = temp.RecordedTimestamp().seconds();
					long lNano = ( (double)temp.RecordedTimestamp().seconds() - ((int)temp.RecordedTimestamp().seconds()) ) * 1000000000;

					CEMSTime emsTime( temp.RecordedTimestamp().year(), temp.RecordedTimestamp().month(), temp.RecordedTimestamp().day(), temp.RecordedTimestamp().hours(),
						temp.RecordedTimestamp().minutes(), temp.RecordedTimestamp().seconds(), lNano );
					//ret.RecordedTimestamp = temp.RecordedTimestamp().seconds()*1e9;
					ret.RecordedTimestamp = emsTime.GetTimeNano();
					std::stringstream ss;
					ss << std::hex << temp.beaconId();					
					ss >> ret.SGBMessageData.i64BeaconID ;

					ss.clear();
					/*ss << std::hex << temp.beaconId23();					
					ss >> ret.SGBMessageData.BeaconID;*/


					ret.wSatID = temp.satId();
					ret.wLutID = temp.lutId();
					ret.wAntennaID = temp.antId();
					HexReadEx( (char*)(temp.beaconMsg() .c_str()), ret.SGBMessageData.BeaconMsg, sizeof( ret.SGBMessageData.BeaconMsg ) * 2 );
					HexReadEx( (char*)(temp.beaconId23() .c_str()), ret.SGBMessageData.BeaconID, sizeof( ret.SGBMessageData.BeaconID ) * 2 );

					ret.dRxFrequency = temp.frequency();
					ret.fCarrierPower = temp.carrierPower();
					ret.wBitErrorMsg = temp.BitErrors();
					ret.SGBMessageData.wCountryCode = temp.countryCode();
					ret.SGBMessageData.dLatitude = temp.Latitude();
					ret.SGBMessageData.dLongitude = temp.Longitude();

					//pRet = EMSEphemerisMapper::Map( temp );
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

	return ret;
}