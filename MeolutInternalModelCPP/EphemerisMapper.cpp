/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "orbit.h"
#include "EphemerisMapper.h"
#include "convutility.h"


Ephemeris*
EMSEphemerisMapper::Map( const auto_ptr<orbit::Ephemeris> pEphemeris )
{
	Ephemeris* pRet = NULL;
	orbit::EphemerisList::ephemeris_type* ephemeris = pEphemeris.get();

	if( ephemeris )
	{
		pRet = new Ephemeris();
		if( pRet )
		{
			pRet->SetSatId( ephemeris->satId() );
			pRet->SetMeanAnomaly( ephemeris->meanAnomaly() );
			pRet->SetMeanMotionDiff( ephemeris->meanMotionDiff() );
			pRet->SetEccentricity( ephemeris->eccentricity() );
			pRet->SetSemiMajor( ephemeris->semiMajor() );
			pRet->SetLongitudeAscNode( ephemeris->inclineAngle() );
			pRet->SetArgPerigee( ephemeris->argPerigee() );
			pRet->SetRateRightAsc( ephemeris->rateRightAsc() );
			pRet->SetRateIncAngle( ephemeris->rateIncAngle() );
			pRet->SetCUC( ephemeris->cuc() );
			pRet->SetCUS( ephemeris->cus() );
			pRet->SetCRC( ephemeris->crc() );
			pRet->SetCRS( ephemeris->crs() );
			pRet->SetCIC( ephemeris->cic() );
			pRet->SetCIS( ephemeris->cis() );
			pRet->SetRefTime( ephemeris->refTime() );
			pRet->SetWeekNumber( ephemeris->weekNumber() );
			pRet->SetExt1( ephemeris->ext1() );

			//meoconfig::users::user_sequence seq = fpConfig->users().user();
			//if( seq.size() > 0 )
			//{
			//	list<UserConfig> lstUserConfig;

			//	for( int i = 0; i < seq.size(); i++ )
			//	{
			//		meoconfig::users::user_type user = seq.at(i);
			//		UserConfig oConfig( user.username(), user.password() );
			//		lstUserConfig.push_back( oConfig );
			//	}
			//	pRet->SetUsers( lstUserConfig );
			//}


			//std::stringstream osStringCO;
			//collector_output_( osStringCO, fpConfig->collector_output() );
			//pRet->SetCollectorOutput( osStringCO.str() );
			//osStringCO.clear();
		}
	}

	return pRet;
}
