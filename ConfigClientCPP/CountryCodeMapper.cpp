/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "CountryCodeMapper.h"

list<CountryCodeConfig*> 
EMSCountryCodeMapper::Map( const auto_ptr<meoconfig::ccodes> pCCodesConfig )
{
	list<CountryCodeConfig*> lstCountryCodeConfigList;

	meoconfig::ccodes* ccodes = pCCodesConfig.get();

	CountryCodeConfig* pCountryCodeConfig = NULL;

	if( ccodes )
	{
		try
		{
			meoconfig::ccodes::ccode_sequence seqMap = ccodes->ccode();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::ccode> countryCodeConfig( new meoconfig::ccode(seqMap.at(i)) );
				pCountryCodeConfig = Map( countryCodeConfig  );
				lstCountryCodeConfigList.push_back( pCountryCodeConfig );
				pCountryCodeConfig = NULL;
			}
		}
		catch( ... )
		{
			if( pCountryCodeConfig )
			{
				delete pCountryCodeConfig;
				pCountryCodeConfig = NULL;
			}

			while( !lstCountryCodeConfigList.empty() )
			{
				pCountryCodeConfig = lstCountryCodeConfigList.front();
				delete pCountryCodeConfig;
				pCountryCodeConfig = NULL;
				lstCountryCodeConfigList.pop_front();
			}
		}
	}

	return lstCountryCodeConfigList;

}

CountryCodeConfig* 
EMSCountryCodeMapper::Map( const auto_ptr<meoconfig::ccode> pCCodeConfig )
{
    CountryCodeConfig* pRet = NULL;

	meoconfig::ccodes::ccode_type* ccodeData = pCCodeConfig.get();

	if ( ccodeData )
	{
		pRet = new CountryCodeConfig();

		pRet->SetID( ccodeData->id().c_str() );
		pRet->SetName( ccodeData->name().c_str() );
		pRet->SetShortName( ccodeData->short_name().c_str() );
	}

	return pRet;
}