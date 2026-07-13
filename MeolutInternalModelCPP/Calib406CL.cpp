/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "Calib406CL.h"

Calib406::Calib406(): m_wType(0), m_ulSatId(0), m_ulLutId(0), m_wAntennaID(0), m_i64BeaconID(0), 
						m_i64TimeOffset(0), m_dFrequency(0.0), m_dFreqOffset(0.0), m_dCarrierPower(0.0), 
						m_dBitRate(0.0), m_dwDataFlags(0), m_dwResolutionFlags(0)
{
	memset( &m_RadiusCoord, 0, sizeof(m_RadiusCoord) );
	memset( &m_VelocityCoord, 0, sizeof(m_VelocityCoord) );
	memset( m_cBeaconMsg, 0, 18 );
	m_time.intTime = 0;
	m_timeMsg.intTime = 0;
}

Calib406::Calib406( const Calib406& x )
{
	m_time			= x.m_time;
	m_wType			= x.m_wType;
	m_ulSatId		= x.m_ulSatId;
	m_ulLutId		= x.m_ulLutId;
	m_wAntennaID	= x.m_wAntennaID;
	m_i64BeaconID	= x.m_i64BeaconID;
	m_timeMsg		= x.m_timeMsg;
	m_i64TimeOffset	= x.m_i64TimeOffset;
	m_dFrequency	= x.m_dFrequency;
	m_dFreqOffset	= x.m_dFreqOffset;
	m_dCarrierPower	= x.m_dCarrierPower;
	m_dBitRate		= x.m_dBitRate;
	m_dwDataFlags	= x.m_dwDataFlags;
	m_RadiusCoord	= x.m_RadiusCoord;
	m_VelocityCoord	= x.m_VelocityCoord;
	m_dwResolutionFlags = x.m_dwResolutionFlags;
	memcpy( m_cBeaconMsg, x.m_cBeaconMsg, sizeof(m_cBeaconMsg) );
}

Calib406::~Calib406()
{
}

void
Calib406::Get(EMSCALIB406DATAEXT& rCalib406Rec)
{
	rCalib406Rec.calib406.hdr.id.time = GetTime();
	rCalib406Rec.calib406.hdr.wType = GetType();
	rCalib406Rec.calib406.hdr.id.ulSatID = GetSatId();
	rCalib406Rec.calib406.hdr.id.ulLutID = GetLutId();
	rCalib406Rec.calib406.wAntennaID = GetAntennaID();
	rCalib406Rec.calib406.i64BeaconID = GetBeaconID();

	memcpy( rCalib406Rec.calib406.cBeaconMsg, m_cBeaconMsg, sizeof(m_cBeaconMsg) );
	rCalib406Rec.calib406.timeMsg = GetTimeMsg();

	rCalib406Rec.calib406.i64TimeOffset = GetTimeOffset();
	rCalib406Rec.calib406.dFrequency = GetFrequency();
	rCalib406Rec.calib406.dFreqOffset = GetFreqOffset();
	rCalib406Rec.calib406.dwResolutionFlags = GetResolutionFlags();

	rCalib406Rec.calib406.dCarrierPower = GetCarrierPower();
	rCalib406Rec.calib406.dBitRate = GetBitRate();
	rCalib406Rec.calib406.dwDataFlags = GetDataFlags();

	rCalib406Rec.extras.SatTPVC.coord.radius = GetRadiusCoord();
	rCalib406Rec.extras.SatTPVC.coord.velocity = GetVelocityCoord();
	rCalib406Rec.extras.SatTPVC.coordSystem = COORDSYS_EarthFixed;
	rCalib406Rec.extras.SatTPVC.vTime.intTime = rCalib406Rec.calib406.timeMsg.intTime;
}