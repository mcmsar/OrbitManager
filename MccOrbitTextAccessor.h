/*********************************************************************
*	              Copyright (c) 2006 by EMS Technologies, Inc.,
*										All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
* reproduced in whole or in part, in any form or by any means whatsoever 
* without the express written permission of EMS Technologies, Inc.
*
********************************************************************/

/*******************************************************************

  Revision Record

	$Log:
	$
********************************************************************/

#ifndef __MCC_ORBITS_TEXT_ACCESSOR_H__
#define __MCC_ORBITS_TEXT_ACCESSOR_H__

#include "sarsattextaccessor1.h"


//! Reads/writes the MCC orbit text file.
class CEMSMccOrbitTxtAccessor : public CEMSSarsatTxtAccessor
{
	public:
		CEMSMccOrbitTxtAccessor();
		CEMSMccOrbitTxtAccessor( const CEMSMccOrbitTxtAccessor& x );
		~CEMSMccOrbitTxtAccessor();

		void Load( const wchar_t* cwszSrcFile );
		void GetTLE2List( CEMSObjectMap<int, EMSTLEDATA2>& romapTLE2 );

	private:
		static const char* ms_cszNameFmt;
		static const char* ms_cszLine1NoCheckSum;
		static const char* ms_cszLine2NoCheckSum;
		static const char* ms_cszLine1;
		static const char* ms_cszLine2;
		static const char* ms_cszFirstTimeDerivative1Fmt;
		static const char* ms_cszFirstTimeDerivative2AFmt;
		static const char* ms_cszFirstTimeDerivative2BFmt;
		static const char* ms_cszTimeDerivative0;

	private:
		void _Load();
		void _Save();
		char _CalcChecksum( const char* cszBuffer );
		int _RemoveTrailingUnprintables( char* szText );
		std::string _ExtractDecimalPortion( const double cdValue );
		std::string _FmtTimeDerivative2Output( const double cdValue );
		std::string _FmtTimeDerivative1Output( const double cdValue );
		void _ConvertNORADTLEtoEMSTLEDATA2( NORADTLE rNoradTLE, EMSTLEDATA2& rEMSTLEdata2 );
	
	private:
		std::wstring m_owszFileName;

		// Map of TLES, keyed by NORAD ID.
		CEMSObjectMap<int,NORADTLE> m_omapTLEs;
};

#endif  //__MCC_ORBITS_TEXT_ACCESSOR_H__