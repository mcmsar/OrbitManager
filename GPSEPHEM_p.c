

/* this ALWAYS GENERATED file contains the proxy stub code */


 /* File created by MIDL compiler version 8.01.0628 */
/* at Mon Jan 18 22:14:07 2038
 */
/* Compiler settings for ..\Common\Include\GPSEPHEM.IDL:
    Oicf, W1, Zp8, env=Win32 (32b run), target_arch=X86 8.01.0628 
    protocol : dce , ms_ext, c_ext, robust
    error checks: allocation ref bounds_check enum stub_data 
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
/* @@MIDL_FILE_HEADING(  ) */

#if !defined(_M_IA64) && !defined(_M_AMD64) && !defined(_ARM_)


#if _MSC_VER >= 1200
#pragma warning(push)
#endif

#pragma warning( disable: 4211 )  /* redefine extern to static */
#pragma warning( disable: 4232 )  /* dllimport identity*/
#pragma warning( disable: 4024 )  /* array to pointer mapping*/
#pragma warning( disable: 4152 )  /* function/data pointer conversion in expression */
#pragma warning( disable: 4100 ) /* unreferenced arguments in x86 call */

#pragma optimize("", off ) 

#define USE_STUBLESS_PROXY


/* verify that the <rpcproxy.h> version is high enough to compile this file*/
#ifndef __REDQ_RPCPROXY_H_VERSION__
#define __REQUIRED_RPCPROXY_H_VERSION__ 475
#endif


#include "rpcproxy.h"
#ifndef __RPCPROXY_H_VERSION__
#error this stub requires an updated version of <rpcproxy.h>
#endif /* __RPCPROXY_H_VERSION__ */


#include "GPSEPHEM.h"

#define TYPE_FORMAT_STRING_SIZE   53                                
#define PROC_FORMAT_STRING_SIZE   43                                
#define EXPR_FORMAT_STRING_SIZE   1                                 
#define TRANSMIT_AS_TABLE_SIZE    0            
#define WIRE_MARSHAL_TABLE_SIZE   0            

typedef struct _GPSEPHEM_MIDL_TYPE_FORMAT_STRING
    {
    short          Pad;
    unsigned char  Format[ TYPE_FORMAT_STRING_SIZE ];
    } GPSEPHEM_MIDL_TYPE_FORMAT_STRING;

typedef struct _GPSEPHEM_MIDL_PROC_FORMAT_STRING
    {
    short          Pad;
    unsigned char  Format[ PROC_FORMAT_STRING_SIZE ];
    } GPSEPHEM_MIDL_PROC_FORMAT_STRING;

typedef struct _GPSEPHEM_MIDL_EXPR_FORMAT_STRING
    {
    long          Pad;
    unsigned char  Format[ EXPR_FORMAT_STRING_SIZE ];
    } GPSEPHEM_MIDL_EXPR_FORMAT_STRING;


static const RPC_SYNTAX_IDENTIFIER  _RpcTransferSyntax_2_0 = 
{{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}};

#if defined(_CONTROL_FLOW_GUARD_XFG)
#define XFG_TRAMPOLINES(ObjectType)\
NDR_SHAREABLE unsigned long ObjectType ## _UserSize_XFG(unsigned long * pFlags, unsigned long Offset, void * pObject)\
{\
return  ObjectType ## _UserSize(pFlags, Offset, (ObjectType *)pObject);\
}\
NDR_SHAREABLE unsigned char * ObjectType ## _UserMarshal_XFG(unsigned long * pFlags, unsigned char * pBuffer, void * pObject)\
{\
return ObjectType ## _UserMarshal(pFlags, pBuffer, (ObjectType *)pObject);\
}\
NDR_SHAREABLE unsigned char * ObjectType ## _UserUnmarshal_XFG(unsigned long * pFlags, unsigned char * pBuffer, void * pObject)\
{\
return ObjectType ## _UserUnmarshal(pFlags, pBuffer, (ObjectType *)pObject);\
}\
NDR_SHAREABLE void ObjectType ## _UserFree_XFG(unsigned long * pFlags, void * pObject)\
{\
ObjectType ## _UserFree(pFlags, (ObjectType *)pObject);\
}
#define XFG_TRAMPOLINES64(ObjectType)\
NDR_SHAREABLE unsigned long ObjectType ## _UserSize64_XFG(unsigned long * pFlags, unsigned long Offset, void * pObject)\
{\
return  ObjectType ## _UserSize64(pFlags, Offset, (ObjectType *)pObject);\
}\
NDR_SHAREABLE unsigned char * ObjectType ## _UserMarshal64_XFG(unsigned long * pFlags, unsigned char * pBuffer, void * pObject)\
{\
return ObjectType ## _UserMarshal64(pFlags, pBuffer, (ObjectType *)pObject);\
}\
NDR_SHAREABLE unsigned char * ObjectType ## _UserUnmarshal64_XFG(unsigned long * pFlags, unsigned char * pBuffer, void * pObject)\
{\
return ObjectType ## _UserUnmarshal64(pFlags, pBuffer, (ObjectType *)pObject);\
}\
NDR_SHAREABLE void ObjectType ## _UserFree64_XFG(unsigned long * pFlags, void * pObject)\
{\
ObjectType ## _UserFree64(pFlags, (ObjectType *)pObject);\
}
#define XFG_BIND_TRAMPOLINES(HandleType, ObjectType)\
static void* ObjectType ## _bind_XFG(HandleType pObject)\
{\
return ObjectType ## _bind((ObjectType) pObject);\
}\
static void ObjectType ## _unbind_XFG(HandleType pObject, handle_t ServerHandle)\
{\
ObjectType ## _unbind((ObjectType) pObject, ServerHandle);\
}
#define XFG_TRAMPOLINE_FPTR(Function) Function ## _XFG
#define XFG_TRAMPOLINE_FPTR_DEPENDENT_SYMBOL(Symbol) Symbol ## _XFG
#else
#define XFG_TRAMPOLINES(ObjectType)
#define XFG_TRAMPOLINES64(ObjectType)
#define XFG_BIND_TRAMPOLINES(HandleType, ObjectType)
#define XFG_TRAMPOLINE_FPTR(Function) Function
#define XFG_TRAMPOLINE_FPTR_DEPENDENT_SYMBOL(Symbol) Symbol
#endif


extern const GPSEPHEM_MIDL_TYPE_FORMAT_STRING GPSEPHEM__MIDL_TypeFormatString;
extern const GPSEPHEM_MIDL_PROC_FORMAT_STRING GPSEPHEM__MIDL_ProcFormatString;
extern const GPSEPHEM_MIDL_EXPR_FORMAT_STRING GPSEPHEM__MIDL_ExprFormatString;

#ifdef __cplusplus
namespace {
#endif

extern const MIDL_STUB_DESC Object_StubDesc;
#ifdef __cplusplus
}
#endif


extern const MIDL_SERVER_INFO IEMSGpsEphemeris_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEMSGpsEphemeris_ProxyInfo;



#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif
#if !(TARGET_IS_NT60_OR_LATER)
#error You need Windows Vista or later to run this stub because it uses these features:
#error   forced complex structure or array, compiled for Windows Vista.
#error However, your C/C++ compilation flags indicate you intend to run this app on earlier systems.
#error This app will fail with the RPC_X_WRONG_STUB_VERSION error.
#endif


static const GPSEPHEM_MIDL_PROC_FORMAT_STRING GPSEPHEM__MIDL_ProcFormatString =
    {
        0,
        {

	/* Procedure GetGpsEphemerisData */

			0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/*  2 */	NdrFcLong( 0x0 ),	/* 0 */
/*  6 */	NdrFcShort( 0x3 ),	/* 3 */
/*  8 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10 */	NdrFcShort( 0x8 ),	/* 8 */
/* 12 */	NdrFcShort( 0x8 ),	/* 8 */
/* 14 */	0x45,		/* Oi2 Flags:  srv must size, has return, has ext, */
			0x3,		/* 3 */
/* 16 */	0x8,		/* 8 */
			0x1,		/* Ext Flags:  new corr desc, */
/* 18 */	NdrFcShort( 0x0 ),	/* 0 */
/* 20 */	NdrFcShort( 0x0 ),	/* 0 */
/* 22 */	NdrFcShort( 0x0 ),	/* 0 */

	/* Parameter ulSatPRN */

/* 24 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 26 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 28 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lpData */

/* 30 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 32 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 34 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */

	/* Return value */

/* 36 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 38 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 40 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

			0x0
        }
    };

static const GPSEPHEM_MIDL_TYPE_FORMAT_STRING GPSEPHEM__MIDL_TypeFormatString =
    {
        0,
        {
			NdrFcShort( 0x0 ),	/* 0 */
/*  2 */	
			0x11, 0x0,	/* FC_RP */
/*  4 */	NdrFcShort( 0x2 ),	/* Offset= 2 (6) */
/*  6 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/*  8 */	NdrFcShort( 0xf2 ),	/* 242 */
/* 10 */	NdrFcShort( 0x0 ),	/* 0 */
/* 12 */	NdrFcShort( 0x0 ),	/* Offset= 0 (12) */
/* 14 */	0x8,		/* FC_LONG */
			0xc,		/* FC_DOUBLE */
/* 16 */	0x8,		/* FC_LONG */
			0x1,		/* FC_BYTE */
/* 18 */	0x1,		/* FC_BYTE */
			0x1,		/* FC_BYTE */
/* 20 */	0x1,		/* FC_BYTE */
			0x8,		/* FC_LONG */
/* 22 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 24 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 26 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 28 */	0x1,		/* FC_BYTE */
			0x1,		/* FC_BYTE */
/* 30 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 32 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 34 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 36 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 38 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 40 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 42 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 44 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 46 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 48 */	0xc,		/* FC_DOUBLE */
			0xc,		/* FC_DOUBLE */
/* 50 */	0xc,		/* FC_DOUBLE */
			0x5b,		/* FC_END */

			0x0
        }
    };


/* Standard interface: __MIDL_itf_GPSEPHEM_0000_0000, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IUnknown, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IEMSGpsEphemeris, ver. 0.0,
   GUID={0xE93E168D,0xB1CF,0x4499,{0x89,0x44,0x42,0x53,0x10,0x49,0xA4,0xE6}} */

#pragma code_seg(".orpc")
static const unsigned short IEMSGpsEphemeris_FormatStringOffsetTable[] =
    {
    0
    };

static const MIDL_STUBLESS_PROXY_INFO IEMSGpsEphemeris_ProxyInfo =
    {
    &Object_StubDesc,
    GPSEPHEM__MIDL_ProcFormatString.Format,
    &IEMSGpsEphemeris_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IEMSGpsEphemeris_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    GPSEPHEM__MIDL_ProcFormatString.Format,
    &IEMSGpsEphemeris_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IEMSGpsEphemerisProxyVtbl = 
{
    &IEMSGpsEphemeris_ProxyInfo,
    &IID_IEMSGpsEphemeris,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IEMSGpsEphemeris::GetGpsEphemerisData */
};

const CInterfaceStubVtbl _IEMSGpsEphemerisStubVtbl =
{
    &IID_IEMSGpsEphemeris,
    &IEMSGpsEphemeris_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_GPSEPHEM_0000_0001, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */

#ifdef __cplusplus
namespace {
#endif
static const MIDL_STUB_DESC Object_StubDesc = 
    {
    0,
    NdrOleAllocate,
    NdrOleFree,
    0,
    0,
    0,
    0,
    0,
    GPSEPHEM__MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x60001, /* Ndr library version */
    0,
    0x8010274, /* MIDL Version 8.1.628 */
    0,
    0,
    0,  /* notify & notify_flag routine table */
    0x1, /* MIDL flag */
    0, /* cs routines */
    0,   /* proxy/server info */
    0
    };
#ifdef __cplusplus
}
#endif

const CInterfaceProxyVtbl * const _GPSEPHEM_ProxyVtblList[] = 
{
    ( CInterfaceProxyVtbl *) &_IEMSGpsEphemerisProxyVtbl,
    0
};

const CInterfaceStubVtbl * const _GPSEPHEM_StubVtblList[] = 
{
    ( CInterfaceStubVtbl *) &_IEMSGpsEphemerisStubVtbl,
    0
};

PCInterfaceName const _GPSEPHEM_InterfaceNamesList[] = 
{
    "IEMSGpsEphemeris",
    0
};


#define _GPSEPHEM_CHECK_IID(n)	IID_GENERIC_CHECK_IID( _GPSEPHEM, pIID, n)

int __stdcall _GPSEPHEM_IID_Lookup( const IID * pIID, int * pIndex )
{
    
    if(!_GPSEPHEM_CHECK_IID(0))
        {
        *pIndex = 0;
        return 1;
        }

    return 0;
}

EXTERN_C const ExtendedProxyFileInfo GPSEPHEM_ProxyFileInfo = 
{
    (PCInterfaceProxyVtblList *) & _GPSEPHEM_ProxyVtblList,
    (PCInterfaceStubVtblList *) & _GPSEPHEM_StubVtblList,
    (const PCInterfaceName * ) & _GPSEPHEM_InterfaceNamesList,
    0, /* no delegation */
    & _GPSEPHEM_IID_Lookup, 
    1,
    2,
    0, /* table of [async_uuid] interfaces */
    0, /* Filler1 */
    0, /* Filler2 */
    0  /* Filler3 */
};
#pragma optimize("", on )
#if _MSC_VER >= 1200
#pragma warning(pop)
#endif


#endif /* !defined(_M_IA64) && !defined(_M_AMD64) && !defined(_ARM_) */

