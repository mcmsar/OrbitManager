/*******************************************************************************
*	Copyright (c) 2016 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

#ifndef __ORBITEXTMSG_XML_ADAPTOR_H__
#define __ORBITEXTMSG_XML_ADAPTOR_H__

#include "orbitExtMsg.h"
#include "EMSEXTMSG.h"
#include <string>
#include <list>
using namespace std;


class CHGTOrbitExtMsgXMLAdaptor
{
	public:
		CHGTOrbitExtMsgXMLAdaptor();
		CHGTOrbitExtMsgXMLAdaptor( const CHGTOrbitExtMsgXMLAdaptor& x );
		virtual ~CHGTOrbitExtMsgXMLAdaptor();

		string GetOrbitExtMsgXMLString(list<HGTMEOORBITVECTOR>& lstOrbitVector);
									  

	private:

};


#endif //__ORBITEXTMSG_XML_ADAPTOR_H__

