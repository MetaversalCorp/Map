/*******************************************************************************************************************************
**                                                                                                                            **
**                                      MVRP_RP1_Map_cpp : Source_IO_RMCObject.cpp                                            **
**                                                                                                                            **
********************************************************************************************************************************
**                              Copyright 2014-2024 Metaversal Corporation. All rights reserved.                              **
*******************************************************************************************************************************/

#include "pch.h"

#include <cmath>
#include <cstdlib>
#include <cstring>

using namespace RMAP::MAP;

/*******************************************************************************************************************************
**                                                     CLASS (Impl)                                                           **
*******************************************************************************************************************************/

class IO_RMCOBJECT::Impl : public RMAP::CORE::IRESPONSE
{
public:
   Impl (IO_RMCOBJECT* pRMCObject) :
      m_pRMCObject (pRMCObject)
   {
   }

   ~Impl ()
   {
      Close_Wait ();
   }

   void onResponse (RMAP::CORE::CLIENT::IACTION* pIAction, int nType, intptr_t pParam) override
   {
      m_pRMCObject->Response (pIAction);
   }

private:
   IO_RMCOBJECT*         m_pRMCObject;
};

/*******************************************************************************************************************************
**                                                     CLASS (FACTORY)                                                      **
*******************************************************************************************************************************/

IO_RMCOBJECT::FACTORY::FACTORY (std::string sID_Service, std::string sID_Model, int wClass, std::map<std::string, const RMAP::CORE::CLIENT::ACTION*>& apAction, bool bIndependent) :
   RMAP::SVC_SOCKETIO::IO_OBJECT::FACTORY (sID_Service, sID_Model, wClass, apAction, bIndependent)
{
}

IO_RMCOBJECT::FACTORY::~FACTORY ()
{
}

RMAP::CORE::SOURCE* IO_RMCOBJECT::FACTORY::Create (RMAP::CORE::CLIENT* pClient)
{
   return new IO_RMCOBJECT (pReference, pClient);
}

/*******************************************************************************************************************************
**                                                   Convert                                                                  **
*******************************************************************************************************************************/

void Convert_RMCOBJECT_BOUNDX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOMMON_BOUND (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_NAMEX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOBJECT_NAME (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_ORBITX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"]       = jRequest_In["twRMCObjectIx"];

   jRequest_Out["Orbit_dttxPeriod"]    = jRequest_In["pOrbit"]["dttxPeriod"];
   jRequest_Out["Orbit_dttxOrigin"]    = jRequest_In["pOrbit"]["dttxOrigin"];
   jRequest_Out["Orbit_dA"]            = jRequest_In["pOrbit"]["dA"];
   jRequest_Out["Orbit_dB"]            = jRequest_In["pOrbit"]["dB"];
   jRequest_Out["Orbit_Precession_dX"] = jRequest_In["pOrbit"]["vPrecession"]["dX"];
   jRequest_Out["Orbit_Precession_dY"] = jRequest_In["pOrbit"]["vPrecession"]["dY"];
   jRequest_Out["Orbit_Precession_dZ"] = jRequest_In["pOrbit"]["vPrecession"]["dZ"];
   jRequest_Out["Orbit_Axis_dX"]       = jRequest_In["pOrbit"]["vAxis"]["dX"];
   jRequest_Out["Orbit_Axis_dY"]       = jRequest_In["pOrbit"]["vAxis"]["dY"];
}

void Convert_RMCOBJECT_OWNERX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOMMON_OWNER (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_POSITIONX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"]         = jRequest_In["twRMCObjectIx"];

   jRequest_Out["Transform_Position_dX"] = jRequest_In["pPosition"]["dX"];
   jRequest_Out["Transform_Position_dY"] = jRequest_In["pPosition"]["dY"];
   jRequest_Out["Transform_Position_dZ"] = jRequest_In["pPosition"]["dZ"];
}

void Convert_RMCOBJECT_PRECESSIONX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   jRequest_Out["Precession_dX"] = jRequest_In["pPrecession"]["dX"];
   jRequest_Out["Precession_dY"] = jRequest_In["pPrecession"]["dY"];
   jRequest_Out["Precession_dZ"] = jRequest_In["pPrecession"]["dZ"];
}

void Convert_RMCOBJECT_PROPERTIESX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOBJECT_PROPERTIES (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_RESOURCEX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOMMON_RESOURCE (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_RINGX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   jRequest_Out["Ring_dInner"]   = jRequest_In["pRing"]["dInner"];
   jRequest_Out["Ring_dOuter"]   = jRequest_In["pRing"]["dOuter"];
}

void Convert_RMCOBJECT_RMCOBJECT_OPENX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOBJECT_NAME (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_TYPE (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_OWNER (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_RESOURCE (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_TRANSFORM (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_ORBIT_SPIN (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_BOUND (jRequest_Out, jRequest_In);
   Convert_RMCOBJECT_PROPERTIES (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_RMTOBJECT_OPENX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMTOBJECT_NAME (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_TYPE (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_OWNER (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_RESOURCE (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_TRANSFORM (jRequest_Out, jRequest_In);
   Convert_RMCOMMON_BOUND (jRequest_Out, jRequest_In);
   Convert_RMTOBJECT_PROPERTIES (jRequest_Out, jRequest_In);
   Convert_DCOORD (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_ROTATIONX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"]         = jRequest_In["twRMCObjectIx"];

   jRequest_Out["Transform_Rotation_dX"] = jRequest_In["pRotation"]["dX"];
   jRequest_Out["Transform_Rotation_dY"] = jRequest_In["pRotation"]["dY"];
   jRequest_Out["Transform_Rotation_dZ"] = jRequest_In["pRotation"]["dZ"];
   jRequest_Out["Transform_Rotation_dW"] = jRequest_In["pRotation"]["dW"];
}

void Convert_RMCOBJECT_SCALEX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"]      = jRequest_In["twRMCObjectIx"];

   jRequest_Out["Transform_Scale_dX"] = jRequest_In["pScale"]["dX"];
   jRequest_Out["Transform_Scale_dY"] = jRequest_In["pScale"]["dY"];
   jRequest_Out["Transform_Scale_dZ"] = jRequest_In["pScale"]["dZ"];
}

void Convert_RMCOBJECT_SPINX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"]         = jRequest_In["twRMCObjectIx"];

   jRequest_Out["Spin_dttxPeriod"]       = jRequest_In["pSpin"]["dttxPeriod"];
   jRequest_Out["Spin_dttxOrigin"]       = jRequest_In["pSpin"]["dttxOrigin"];
   jRequest_Out["Transform_Position_dX"] = jRequest_In["pSpin"]["vPosition"]["dX"];
   jRequest_Out["Transform_Position_dY"] = jRequest_In["pSpin"]["vPosition"]["dY"];
   jRequest_Out["Transform_Position_dZ"] = jRequest_In["pSpin"]["vPosition"]["dZ"];
}

void Convert_RMCOBJECT_TYPEX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOMMON_TYPE (jRequest_Out, jRequest_In);
}

/*******************************************************************************************************************************
**                                                   CLASS (IO_RMCOBJECT)                                                     **
*******************************************************************************************************************************/

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_UPDATEX
(
   "RMCObject:update",
   "{"
      "\"twRMCObjectIx\"                     : 0"
   "}",
   NULL
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_SEARCHX
(
   "RMCObject:search",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"dX\"                                : 0,"
      "\"dY\"                                : 0,"
      "\"dZ\"                                : 0,"
      "\"sText\"                             : \"\""
   "}",
   NULL
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_INFOX
(
   "RMCObject:info",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"sType\"                             : \"\""
   "}",
   NULL
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_BOUNDX
(
   "RMCObject:bound",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pBound\"                            :"
      "{"
         "\"dX\"                             : 0," 
         "\"dY\"                             : 0," 
         "\"dZ\"                             : 0"
      "}"
   "}",
   Convert_RMCOBJECT_BOUNDX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_NAMEX
(
   "RMCObject:name",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pName\"                             :"
      "{"
         "\"wsRMCObjectId\"                  : \"\""
      "}"
   "}",
   Convert_RMCOBJECT_NAMEX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_ORBITX
(
   "RMCObject:orbit",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pOrbit\"                            :"
      "{"
         "\"dttxPeriod\"                     : 0,"
         "\"dttxOrigin\"                     : 0,"
         "\"dA\"                             : 0,"
         "\"dB\"                             : 0,"
         "\"vPrecession\"                    : { \"dX\": 0, \"dY\": 0, \"dZ\": 0             },"
         "\"vAxis\"                          : { \"dX\": 0, \"dY\": 0                        }"
      "}"
   "}",
   Convert_RMCOBJECT_ORBITX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_OWNERX
(
   "RMCObject:owner",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pOwner\"                            :"
      "{"
         "\"twRPersonaIx\"                   : 0"
      "}"
   "}",
   Convert_RMCOBJECT_OWNERX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_POSITIONX
(
   "RMCObject:position",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pPosition\"                         : { \"dX\": 0, \"dY\": 0, \"dZ\": 0 }"
   "}",
   Convert_RMCOBJECT_POSITIONX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_PRECESSIONX
(
   "RMCObject:precession",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pPrecession\"                       : { \"dX\": 0, \"dY\": 0, \"dZ\": 0 }"
   "}",
   Convert_RMCOBJECT_PRECESSIONX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_PROPERTIESX
(
   "RMCObject:properties",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pProperties\"                       :"
      "{"
         "\"fMass\"                          : 0.0,"
         "\"fGravity\"                       : 0.0,"
         "\"fColor\"                         : 0.0,"
         "\"fBrightness\"                    : 0.0,"
         "\"fReflectivity\"                  : 0.0"
      "}"
   "}",
   Convert_RMCOBJECT_PROPERTIESX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_RESOURCEX
(
   "RMCObject:resource",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pResource\"                         :"
      "{"
         "\"qwResource\"                     : 0,"
         "\"sName\"                          : \"\","
         "\"sReference\"                     : \"\""
      "}"
   "}",
   Convert_RMCOBJECT_RESOURCEX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_RINGX
(
   "RMCObject:ring",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pRing\"                             :"
      "{"
         "\"dInner\"                         : 0,"
         "\"dOuter\"                         : 0"
      "}"
   "}",
   Convert_RMCOBJECT_RINGX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_RMCOBJECT_OPENX
(
   "RMCObject:rmcobject_open",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pName\"                             :"
      "{"
         "\"wsRMCObjectId\"                  : \"\""
      "},"
      "\"pType\"                             :"
      "{"
         "\"bType\"                          : 0,"
         "\"bSubtype\"                       : 0,"
         "\"bFiction\"                       : 0,"
         "\"bMovable\"                       : 0"
      "},"
      "\"pOwner\"                            :"
      "{"
         "\"twRPersonaIx\"                   : 0"
      "},"
      "\"pResource\"                         :"
      "{"
         "\"qwResource\"                     : 0,"
         "\"sName\"                          : \"\","
         "\"sReference\"                     : \"\""
      "},"
      "\"pTransform\"                        :"
      "{"
         "\"vPosition\"                      : { \"dX\": 0, \"dY\": 0, \"dZ\": 0             },"
         "\"qRotation\"                      : { \"dX\": 0, \"dY\": 0, \"dZ\": 0, \"dW\": 0  },"
         "\"vScale\"                         : { \"dX\": 0, \"dY\": 0, \"dZ\": 0             }"
      "},"
      "\"pOrbit_Spin\"                       :"
      "{"
         "\"dttxPeriod\"                     : 0,"
         "\"dttxOrigin\"                     : 0,"
         "\"dA\"                             : 0,"
         "\"dB\"                             : 0"
      "},"
      "\"pBound\"                            :"
      "{"
         "\"dX\"                             : 0," 
         "\"dY\"                             : 0," 
         "\"dZ\"                             : 0"
      "},"
      "\"pProperties\"                       :"
      "{"
         "\"fMass\"                          : 0.0,"
         "\"fGravity\"                       : 0.0,"
         "\"fColor\"                         : 0.0,"
         "\"fBrightness\"                    : 0.0,"
         "\"fReflectivity\"                  : 0.0"
      "}"
   "}",
   Convert_RMCOBJECT_RMCOBJECT_OPENX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_RMCOBJECT_CLOSEX
(
   "RMCObject:rmcobject_close",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"twRMCObjectIx_Close\"               : 0,"
      "\"bDeleteAll\"                        : 0"
   "}",
   NULL
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_RMTOBJECT_OPENX
(
   "RMCObject:rmtobject_open",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pName\"                             :"
      "{"
         "\"wsRMTObjectId\"                  : \"\""
      "},"
      "\"pType\"                             :"
      "{"
         "\"bType\"                          : 0,"
         "\"bSubtype\"                       : 0,"
         "\"bFiction\"                       : 0,"
         "\"bMovable\"                       : 0"
      "},"
      "\"pOwner\"                            :"
      "{"
         "\"twRPersonaIx\"                   : 0"
      "},"
      "\"pResource\"                         :"
      "{"
         "\"qwResource\"                     : 0,"
         "\"sName\"                          : \"\","
         "\"sReference\"                     : \"\""
      "},"
      "\"pTransform\"                        :"
      "{"
         "\"vPosition\"                      : { \"dX\": 0, \"dY\": 0, \"dZ\": 0             },"
         "\"qRotation\"                      : { \"dX\": 0, \"dY\": 0, \"dZ\": 0, \"dW\": 0  },"
         "\"vScale\"                         : { \"dX\": 0, \"dY\": 0, \"dZ\": 0             }"
      "},"
      "\"pBound\"                            :"
      "{"
         "\"dX\"                             : 0," 
         "\"dY\"                             : 0," 
         "\"dZ\"                             : 0"
      "},"
      "\"pProperties\"                       :"
      "{"
         "\"bLockToGround\"                  : 0.0,"
         "\"bYouth\"                         : 0.0,"
         "\"bAdult\"                         : 0.0,"
         "\"bAvatar\"                        : 0.0"
      "},"
      "\"pCoord\"                            :"
      "{"
         "\"bCoord\"                         : 0,"
         "\"dA\"                             : 0,"
         "\"dB\"                             : 0,"
         "\"dC\"                             : 0"
      "}"
   "}",
   Convert_RMCOBJECT_RMTOBJECT_OPENX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_RMTOBJECT_CLOSEX
(
   "RMCObject:rmtobject_close",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"twRMTObjectIx_Close\"               : 0,"
      "\"bDeleteAll\"                        : 0"
   "}",
   NULL
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_ROTATIONX
(
   "RMCObject:rotation",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pRotation\"                         : { \"dX\": 0, \"dY\": 0, \"dZ\": 0, \"dW\": 0 }"
   "}",
   Convert_RMCOBJECT_ROTATIONX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_SCALEX
(
   "RMCObject:scale",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pScale\"                            : { \"dX\": 0, \"dY\": 0, \"dZ\": 0 }"
   "}",
   Convert_RMCOBJECT_SCALEX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_SPINX
(
   "RMCObject:spin",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pSpin\"                             :"
      "{"
         "\"dttxPeriod\"                     : 0,"
         "\"dttxOrigin\"                     : 0,"
         "\"vPosition\"                      : { \"dX\": 0, \"dY\": 0, \"dZ\": 0 }"
      "}"
   "}",
   Convert_RMCOBJECT_SPINX
);

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_TYPEX
(
   "RMCObject:",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pType\"                             :"
      "{"
         "\"bType\"                          : 0,"
         "\"bSubtype\"                       : 0,"
         "\"bFiction\"                       : 0,"
         "\"bMovable\"                       : 0"
      "}"
   "}",
   Convert_RMCOBJECT_TYPEX
);


std::map<std::string, const RMAP::CORE::CLIENT::ACTION*> IO_RMCOBJECT::aAction =
{
   { "UPDATE",             &IO_RMCOBJECT_UPDATEX            },
   { "SEARCH",             &IO_RMCOBJECT_SEARCHX            },
   { "INFO",               &IO_RMCOBJECT_INFOX              },
   { "BOUND",              &IO_RMCOBJECT_BOUNDX             },
   { "NAME",               &IO_RMCOBJECT_NAMEX              },
   { "ORBIT",              &IO_RMCOBJECT_ORBITX             },
   { "OWNER",              &IO_RMCOBJECT_OWNERX             },
   { "POSITION",           &IO_RMCOBJECT_POSITIONX          },
   { "PRECESSION",         &IO_RMCOBJECT_PRECESSIONX        },
   { "PROPERTIES",         &IO_RMCOBJECT_PROPERTIESX        },
   { "RESOURCE",           &IO_RMCOBJECT_RESOURCEX          },
   { "RING",               &IO_RMCOBJECT_RINGX              },
   { "RMCOBJECT_OPEN",     &IO_RMCOBJECT_RMCOBJECT_OPENX    },
   { "RMCOBJECT_CLOSE",    &IO_RMCOBJECT_RMCOBJECT_CLOSEX   },
   { "RMTOBJECT_OPEN",     &IO_RMCOBJECT_RMTOBJECT_OPENX    },
   { "RMTOBJECT_CLOSE",    &IO_RMCOBJECT_RMTOBJECT_CLOSEX   },
   { "ROTATION",           &IO_RMCOBJECT_ROTATIONX          },
   { "SCALE",              &IO_RMCOBJECT_SCALEX             },
   { "SPIN",               &IO_RMCOBJECT_SPINX              },
   { "TYPE",               &IO_RMCOBJECT_TYPEX              },
};

IO_RMCOBJECT::IO_RMCOBJECT (RMAP::CORE::MEM::SOURCE::REFERENCE* pReference, RMAP::CORE::CLIENT* pClient) :
   IO_OBJECT (pReference, pClient),
   m_pImpl (new Impl (this))
{
}

IO_RMCOBJECT::~IO_RMCOBJECT ()
{
   delete m_pImpl;
}

void IO_RMCOBJECT::init ()
{
}

IO_RMCOBJECT::FACTORY* IO_RMCOBJECT::factory ()
{
   return new FACTORY ("Socket.IO", "RMCObject", MAP_OBJECT_CLASS_CELESTIAL, aAction, true);
}

// A colour: "RRGGBB" (a leading "#" or "0x" is allowed) or its integer value.
static void Color_Read (const ordered_json& j, const char* sKey, uint32_t& nColor)
{
   const ordered_json* pValue = Json_Member (j, sKey);

   if (pValue  &&  pValue->is_string ())
   {
      std::string sColor  = pValue->get<std::string> ();
      size_t      nOffset = 0;

      if (!sColor.empty ()  &&  sColor[0] == '#')
         nOffset = 1;
      else if (sColor.size () >= 2  &&  sColor[0] == '0'  &&  (sColor[1] == 'x'  ||  sColor[1] == 'X'))
         nOffset = 2;

      nColor = static_cast<uint32_t> (strtoul (sColor.c_str () + nOffset, NULL, 16));
   }
   else if (pValue  &&  pValue->is_number ()  &&  pValue->get<double> () >= 0.0  &&  pValue->get<double> () <= 4294967295.0)
      nColor = static_cast<uint32_t> (pValue->get<double> ());
}

void IO_RMCOBJECT::Read (ordered_json& jSrc, RMAP::CORE::MODEL* pModel)
{
   RMCOBJECT*                      pModelIO     = dynamic_cast<RMCOBJECT*> (pModel);
   const ordered_json&             j            = jSrc;
   const ordered_json*             pOrbit       = Json_Group (j, "Orbit");
   const ordered_json*             pSpin        = Json_Group (j, "Spin");
   const ordered_json*             pRing        = Json_Group (j, "Ring");
   const ordered_json*             pResource    = Json_Group (j, "Resource");
   MAP_OBJECT_TYPE                 Type         = {};
   MAP_OBJECT_OWNER                Owner        = {};
   MAP_OBJECT_TRANSFORM            Transform    = {};
   MAP_OBJECT_ORBIT_CELESTIAL      Orbit_Spin   = {};
   MAP_OBJECT_BOUND                Bound        = {};
   MAP_OBJECT_PROPERTIES_CELESTIAL Properties   = {};
   int64_t                         nOwner       = 0;
   int64_t                         nResource    = 0;
   int64_t                         nChildren    = 0;
   double                          dTemperature = 0.0;
   uint32_t                        nColor       = 0;
   std::string                     sReference;

   Type.bType    = Json_Byte_Read (j, "bType");
   Type.bSubtype = Json_Byte_Read (j, "bSubtype");
   Type.bFiction = Json_Byte_Read (j, "bFiction");

   Json_Integer_Read (j, "twRPersonaIx", nOwner);
   Owner.twOwner = static_cast<uint64_t> (nOwner);

   Transform.d4Rotation[3] = 1.0;
   Transform.d3Scale[0]    = 1.0;
   Transform.d3Scale[1]    = 1.0;
   Transform.d3Scale[2]    = 1.0;

   // Position holds what the object's type reads there: an orbit's element
   // rates, a body's tilt rate, else a position. Only one of them is sent.
   Json_Array_Read (j, "dp3Position",   Transform.d3Position, 3);
   Json_Array_Read (j, "dv3Precession", Transform.d3Position, 3);
   if (pOrbit)
      Json_Array_Read (*pOrbit, "d3Precession", Transform.d3Position, 3);

   Json_Array_Read (j, "dq4Rotation", Transform.d4Rotation, 4);
   Json_Array_Read (j, "dd3Scale",    Transform.d3Scale,    3);
   Json_Array_Read (j, "dd3Bound",    Bound.d3Max,          3);

   // Orbit, Spin and Ring share the orbit fields.
   if (pOrbit)
   {
      Json_Integer_Read (*pOrbit, "dttxPeriod", Orbit_Spin.dttxPeriod);
      Json_Integer_Read (*pOrbit, "dttxOrigin", Orbit_Spin.dttxOrigin);
      Json_Double_Read  (*pOrbit, "dA",         Orbit_Spin.dA);
      Json_Double_Read  (*pOrbit, "dB",         Orbit_Spin.dB);
   }
   else if (pSpin)
   {
      Json_Integer_Read (*pSpin, "dttxPeriod", Orbit_Spin.dttxPeriod);
      Json_Integer_Read (*pSpin, "dttxOrigin", Orbit_Spin.dttxOrigin);
   }

   if (pRing)
   {
      Json_Double_Read (*pRing, "dOuter", Orbit_Spin.dA);
      Json_Double_Read (*pRing, "dInner", Orbit_Spin.dB);
   }

   // fColor holds a star's temperature (kelvin) or anything else's colour as
   // that integer's bits.
   Json_Float_Read (j, "fMass",         Properties.fMass);
   Json_Float_Read (j, "fGravity",      Properties.fGravity);
   Json_Float_Read (j, "fBrightness",   Properties.fBrightness);
   Json_Float_Read (j, "fReflectivity", Properties.fReflectivity);

   if (Type.bType == MAP_OBJECT_CELESTIAL::MAP_OBJECT_TYPE_CELESTIAL_STAR)
   {
      Json_Double_Read (j, "fTemperature", dTemperature);

      if (dTemperature >= 0.0  &&  dTemperature <= 4294967295.0)
         nColor = static_cast<uint32_t> (dTemperature);
   }
   else
      Color_Read (j, "rgbColor", nColor);

   memcpy (&Properties.fColor, &nColor, sizeof (Properties.fColor));

   // An orbit's node axis shares fBrightness and fReflectivity (x, y; z is
   // implied). Only a unit vector with z of 0 or more is taken.
   if (pOrbit)
   {
      double d3Axis[3] = {};

      if (Json_Array_Read (*pOrbit, "dv3Axis", d3Axis, 3)  &&  d3Axis[2] >= 0.0  &&  std::fabs (d3Axis[0] * d3Axis[0] + d3Axis[1] * d3Axis[1] + d3Axis[2] * d3Axis[2] - 1.0) <= 1e-6)
      {
         Properties.fBrightness   = static_cast<float> (d3Axis[0]);
         Properties.fReflectivity = static_cast<float> (d3Axis[1]);
      }
   }

   if (pResource)
   {
      Json_Integer_Read (*pResource, "qwResource", nResource);
      sReference = Json_Text (*pResource, "sReference");
   }
   if (Json_Member (j, "sAttachment"))
      sReference = Json_Text (j, "sAttachment");

   Json_Integer_Read (j, "nChildren", nChildren);

   pModelIO->Name (RMAP::CORE::UTILS::UTF8_to_Wchar (Json_Text (j, "wsName").c_str ()));
   pModelIO->Type (Type);
   pModelIO->Owner (Owner);
   pModelIO->Resource (static_cast<uint64_t> (nResource), pResource ? Json_Text (*pResource, "sName") : std::string (), sReference);
   pModelIO->Transform (Transform);
   pModelIO->Orbit_Spin (Orbit_Spin);
   pModelIO->Bound (Bound);
   pModelIO->Properties (Properties);
   pModelIO->Children (nChildren > 0 ? static_cast<uint32_t> (nChildren) : 0);
}

// Placement: the form (orbit, spin, ring, precession or position) follows from the type and the orbit, and outside an
// orbit fBrightness and fReflectivity are sent only when set.
void IO_RMCOBJECT::MergeData (ordered_json& jChange)
{
   if (jChange.is_object ())
   {
      ClearGroup (jChange, { "Orbit", "Spin", "Ring", "dv3Precession", "dp3Position", "fBrightness", "fReflectivity" });
      ClearGroup (jChange, { "fTemperature", "rgbColor" });
      ClearGroup (jChange, { "Resource", "sAttachment" });
   }

   IO_OBJECT::MergeData (jChange);
}

bool IO_RMCOBJECT::Attach ()
{
   bool bResult = IO_OBJECT::Attach ();

   if (bResult)
   {
      RMCOBJECT* pModelIO = dynamic_cast<RMCOBJECT*> (pModel ());
      RMAP::SVC_SOCKETIO::CLIENT::IACTION* pIAction = dynamic_cast<RMAP::SVC_SOCKETIO::CLIENT::IACTION*> (Request ("UPDATE"));
      ordered_json& pRequest = pIAction->GetRequest ();

      pRequest["twRMCObjectIx"] = pModelIO->twObjectIx ();

      pIAction->Send (this->m_pImpl, 0, 0);
   }

   return bResult;
}

/******************************************************************************************************************************/
