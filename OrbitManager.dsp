# Microsoft Developer Studio Project File - Name="OrbitManager" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=OrbitManager - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "OrbitManager.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "OrbitManager.mak" CFG="OrbitManager - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "OrbitManager - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "OrbitManager - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "OrbitManager - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MT /W3 /GX /O2 /I "..\common\include" /I "..\3rd party\microsoft\microsoft sdk\include" /I "..\3rd party\microsoft\msxml4" /D "TRACE" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /D "_WIN32_DCOM" /D "_MT" /D "_WIN32_WINNT#0x0400" /D "WINVER#0x0400" /D EMS_USE_NEW_SAT_ENCODER=1 /FR /YX /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386 /out:"Release/EMS600OrbitManager.exe"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "OrbitManager - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /I "..\common\include" /I "..\3rd party\microsoft\microsoft sdk\include" /I "..\3rd party\microsoft\msxml4" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /D "_WIN32_DCOM" /D "_MT" /D "_WIN32_WINNT#0x0400" /D "WINVER#0x0400" /D EMS_USE_NEW_SAT_ENCODER=1 /FR /YX /FD /GZ /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /out:"Debug/EMS600OrbitManager.exe" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "OrbitManager - Win32 Release"
# Name "OrbitManager - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\Common\AOBJBASE.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\ConfigurationAccessor.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\convutility.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\EMSCLOCK.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\EMSCONFG.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\EMSCOORD.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\emsdomdocument.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\emsdomnode.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\emsdomnodelist.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\EMSEARTH.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\EMSEXCPT.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\emsgpsconvert.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\emsgpsephem.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\EMSGPSOrbit.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\emsJavGpsEphem.cpp
# End Source File
# Begin Source File

SOURCE=.\EMSOM.RC
# End Source File
# Begin Source File

SOURCE=.\EMSOMConfig.cpp
# End Source File
# Begin Source File

SOURCE=.\EMSOrbitManager.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\emsprocesstle.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\EMSRANGE.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\EMSRGKEY.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\emsSymGpsEphem.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\EMSTIME.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\emstleconv.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\EMSVECTR.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\Eservice.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\glosatidlookup.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\Include\GPSEPHEM.IDL

!IF  "$(CFG)" == "OrbitManager - Win32 Release"

# PROP Ignore_Default_Tool 1
# Begin Custom Build
InputPath=..\Common\Include\GPSEPHEM.IDL
InputName=GPSEPHEM

"$(InputName).h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	midl /I ..\common\include $(InputPath) 
	copy $(InputName).h ..\common\include\$(InputName).h 
	
# End Custom Build

!ELSEIF  "$(CFG)" == "OrbitManager - Win32 Debug"

# PROP Ignore_Default_Tool 1
# Begin Custom Build
InputPath=..\Common\Include\GPSEPHEM.IDL
InputName=GPSEPHEM

"$(InputName).h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	midl /I ..\common\include $(InputPath) 
	copy $(InputName).h ..\common\include\$(InputName).h 
	
# End Custom Build

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\Common\Include\JavadIF.IDL

!IF  "$(CFG)" == "OrbitManager - Win32 Release"

# Begin Custom Build
InputPath=..\Common\Include\JavadIF.IDL
InputName=JavadIF

"$(InputName).h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	midl /I ..\common\include $(InputPath) 
	copy $(InputName).h ..\common\include\$(InputName).h 
	
# End Custom Build

!ELSEIF  "$(CFG)" == "OrbitManager - Win32 Debug"

# Begin Custom Build
InputPath=..\Common\Include\JavadIF.IDL
InputName=JavadIF

"$(InputName).h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	midl /I ..\common\include $(InputPath) 
	copy $(InputName).h ..\common\include\$(InputName).h 
	
# End Custom Build

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\Common\LOGEVENT.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\LogHelper.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\LogMsgParam.cpp
# End Source File
# Begin Source File

SOURCE=..\Common\PKSINK.CPP
# End Source File
# Begin Source File

SOURCE=..\Common\PKSOURCE.CPP
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\Common\Include\emsJavGpsEphem.h
# End Source File
# Begin Source File

SOURCE=.\EMSOMConfig.h
# End Source File
# Begin Source File

SOURCE=.\EMSOMSERVICE.h
# End Source File
# Begin Source File

SOURCE=..\Common\Include\emsSymGpsEphem.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\Common\EMSOMMSGS.mc

!IF  "$(CFG)" == "OrbitManager - Win32 Release"

!ELSEIF  "$(CFG)" == "OrbitManager - Win32 Debug"

# PROP Ignore_Default_Tool 1
# Begin Custom Build
InputPath=..\Common\EMSOMMSGS.mc

"EMSOMMSGS.h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	mc $(InputPath)

# End Custom Build

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\Common\MASTMSGS.MC

!IF  "$(CFG)" == "OrbitManager - Win32 Release"

!ELSEIF  "$(CFG)" == "OrbitManager - Win32 Debug"

# PROP Ignore_Default_Tool 1
# Begin Custom Build
InputPath=..\Common\MASTMSGS.MC
InputName=MASTMSGS

"$(InputName).h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	mc $(InputPath) 
	copy $(InputName).h ..\common\include\$(InputName).h 
	
# End Custom Build

!ENDIF 

# End Source File
# End Group
# End Target
# End Project
