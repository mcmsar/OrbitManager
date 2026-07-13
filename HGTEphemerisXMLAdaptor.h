/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

#ifndef __EPHEMERIS_XML_ADAPTOR_H__
#define __EPHEMERIS_XML_ADAPTOR_H__

#include "gpsEphem.h"
#include "orbit.h"

#include <string>
#include <list>
using namespace std;

class CHGTEphemerisXMLAdaptor
{
	public:
		CHGTEphemerisXMLAdaptor();
		CHGTEphemerisXMLAdaptor( const CHGTEphemerisXMLAdaptor& x );
		virtual ~CHGTEphemerisXMLAdaptor();

		string GetEphemerisXMLString( const ULONG culRecs,
									  const EMSSCALEDEPHEMERISDATAEX caEphemeris[  ] );

	private:

};


#endif //__EPHEMERIS_XML_ADAPTOR_H__

