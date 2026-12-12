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

void Convert_RMCOBJECT_ORBIT_SPINX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOMMON_ORBIT_SPIN (jRequest_Out, jRequest_In);
}

void Convert_RMCOBJECT_OWNERX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOMMON_OWNER (jRequest_Out, jRequest_In);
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

void Convert_RMCOBJECT_TRANSFORMX (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["twRMCObjectIx"] = jRequest_In["twRMCObjectIx"];

   Convert_RMCOMMON_TRANSFORM (jRequest_Out, jRequest_In);
   Convert_DCOORD (jRequest_Out, jRequest_In);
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

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_ORBIT_SPINX
(
   "RMCObject:orbit_spin",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pOrbit_Spin\"                       :"
      "{"
         "\"dtxPeriod\"                      : 0,"
         "\"dtxOrigin\"                      : 0,"
         "\"dA\"                             : 0,"
         "\"dB\"                             : 0"
      "}"
   "}",
   Convert_RMCOBJECT_ORBIT_SPINX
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
         "\"dtxPeriod\"                      : 0,"
         "\"dtxOrigin\"                      : 0,"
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

static const RMAP::SVC_SOCKETIO::CLIENT::ACTION IO_RMCOBJECT_TRANSFORMX
(
   "RMCObject:transform",
   "{"
      "\"twRMCObjectIx\"                     : 0,"
      "\"pTransform\"                        :"
      "{"
         "\"vPosition\"                      : { \"dX\": 0, \"dY\": 0, \"dZ\": 0             },"
         "\"qRotation\"                      : { \"dX\": 0, \"dY\": 0, \"dZ\": 0, \"dW\": 0  },"
         "\"vScale\"                         : { \"dX\": 0, \"dY\": 0, \"dZ\": 0             }"
      "},"
      "\"pCoord\"                            :"
      "{"
         "\"bCoord\"                         : 0,"
         "\"dA\"                             : 0,"
         "\"dB\"                             : 0,"
         "\"dC\"                             : 0"
      "}"
   "}",
   Convert_RMCOBJECT_TRANSFORMX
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
   { "ORBIT_SPIN",         &IO_RMCOBJECT_ORBIT_SPINX        },
   { "OWNER",              &IO_RMCOBJECT_OWNERX             },
   { "PROPERTIES",         &IO_RMCOBJECT_PROPERTIESX        },
   { "RESOURCE",           &IO_RMCOBJECT_RESOURCEX          },
   { "RMCOBJECT_OPEN",     &IO_RMCOBJECT_RMCOBJECT_OPENX    },
   { "RMCOBJECT_CLOSE",    &IO_RMCOBJECT_RMCOBJECT_CLOSEX   },
   { "RMTOBJECT_OPEN",     &IO_RMCOBJECT_RMTOBJECT_OPENX    },
   { "RMTOBJECT_CLOSE",    &IO_RMCOBJECT_RMTOBJECT_CLOSEX   },
   { "TRANSFORM",          &IO_RMCOBJECT_TRANSFORMX         },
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

// Reading one object. A field that is missing or of the wrong JSON type keeps
// its default; nothing here may throw, since it runs on the socket thread.

static const ordered_json* Member (const ordered_json& j, const char* sKey)
{
   const ordered_json* pResult = NULL;

   if (j.is_object ())
   {
      auto it = j.find (sKey);

      if (it != j.end ())
         pResult = &*it;
   }

   return pResult;
}

static const ordered_json* Group (const ordered_json& j, const char* sKey)
{
   const ordered_json* pResult = Member (j, sKey);

   return (pResult  &&  pResult->is_object ()) ? pResult : NULL;
}

static std::string Text (const ordered_json& j, const char* sKey)
{
   const ordered_json* pValue = Member (j, sKey);

   return (pValue  &&  pValue->is_string ()) ? pValue->get<std::string> () : std::string ();
}

static void Double_Read (const ordered_json& j, const char* sKey, double& dValue)
{
   const ordered_json* pValue = Member (j, sKey);

   if (pValue  &&  pValue->is_number ())
      dValue = pValue->get<double> ();
}

static void Float_Read (const ordered_json& j, const char* sKey, float& fValue)
{
   const ordered_json* pValue = Member (j, sKey);

   if (pValue  &&  pValue->is_number ())
      fValue = pValue->get<float> ();
}

static void Integer_Read (const ordered_json& j, const char* sKey, int64_t& nValue)
{
   const ordered_json* pValue = Member (j, sKey);

   if (pValue  &&  pValue->is_number_integer ())
      nValue = pValue->get<int64_t> ();
   else if (pValue  &&  pValue->is_number ())
      nValue = static_cast<int64_t> (pValue->get<double> ());
}

static uint8_t Byte_Read (const ordered_json& j, const char* sKey)
{
   int64_t nValue = 0;

   Integer_Read (j, sKey, nValue);

   return (nValue >= 0  &&  nValue <= 255) ? static_cast<uint8_t> (nValue) : 0;
}

// An array of exactly nCount numbers.
static bool Array_Read (const ordered_json& j, const char* sKey, double* pd, size_t nCount)
{
   const ordered_json* pValue  = Member (j, sKey);
   bool                bResult = pValue  &&  pValue->is_array ()  &&  pValue->size () == nCount;

   for (size_t n = 0; bResult  &&  n < nCount; n++)
      bResult = (*pValue)[n].is_number ();

   for (size_t n = 0; bResult  &&  n < nCount; n++)
      pd[n] = (*pValue)[n].get<double> ();

   return bResult;
}

// A colour: "RRGGBB" (a leading "#" or "0x" is allowed) or its integer value.
static void Color_Read (const ordered_json& j, const char* sKey, uint32_t& nColor)
{
   const ordered_json* pValue = Member (j, sKey);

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
   const ordered_json*             pOrbit       = Group (j, "Orbit");
   const ordered_json*             pSpin        = Group (j, "Spin");
   const ordered_json*             pRing        = Group (j, "Ring");
   const ordered_json*             pResource    = Group (j, "Resource");
   MAP_OBJECT_TYPE                 Type         = {};
   MAP_OBJECT_OWNER                Owner        = {};
   MAP_OBJECT_TRANSFORM            Transform    = {};
   MAP_OBJECT_ORBIT_CELESTIAL      Orbit_Spin   = {};
   MAP_OBJECT_BOUND                Bound        = {};
   MAP_OBJECT_PROPERTIES_CELESTIAL Properties   = {};
   int64_t                         nResource    = 0;
   int64_t                         nChildren    = 0;
   double                          dTemperature = 0.0;
   uint32_t                        nColor       = 0;
   std::string                     sReference;

   Type.bType    = Byte_Read (j, "bType");
   Type.bSubtype = Byte_Read (j, "bSubtype");
   Type.bFiction = Byte_Read (j, "bFiction");

   Transform.d4Rotation[3] = 1.0;
   Transform.d3Scale[0]    = 1.0;
   Transform.d3Scale[1]    = 1.0;
   Transform.d3Scale[2]    = 1.0;

   // Position holds what the object's type reads there: an orbit's element
   // rates, a body's tilt rate, else a position. Only one of them is sent.
   Array_Read (j, "dp3Position",   Transform.d3Position, 3);
   Array_Read (j, "dv3Precession", Transform.d3Position, 3);
   if (pOrbit)
      Array_Read (*pOrbit, "d3Precession", Transform.d3Position, 3);

   Array_Read (j, "dq4Rotation", Transform.d4Rotation, 4);
   Array_Read (j, "dd3Scale",    Transform.d3Scale,    3);
   Array_Read (j, "dd3Bound",    Bound.d3Max,          3);

   // Orbit, Spin and Ring share the orbit fields.
   if (pOrbit)
   {
      Integer_Read (*pOrbit, "dtxPeriod", Orbit_Spin.dtxPeriod);
      Integer_Read (*pOrbit, "dtxOrigin", Orbit_Spin.dtxOrigin);
      Double_Read  (*pOrbit, "dA",        Orbit_Spin.dA);
      Double_Read  (*pOrbit, "dB",        Orbit_Spin.dB);
   }
   else if (pSpin)
   {
      Integer_Read (*pSpin, "dtxPeriod", Orbit_Spin.dtxPeriod);
      Integer_Read (*pSpin, "dtxOrigin", Orbit_Spin.dtxOrigin);
   }

   if (pRing)
   {
      Double_Read (*pRing, "dOuter", Orbit_Spin.dA);
      Double_Read (*pRing, "dInner", Orbit_Spin.dB);
   }

   // fColor holds a star's temperature (kelvin) or anything else's colour as
   // that integer's bits.
   Float_Read (j, "fMass",         Properties.fMass);
   Float_Read (j, "fGravity",      Properties.fGravity);
   Float_Read (j, "fBrightness",   Properties.fBrightness);
   Float_Read (j, "fReflectivity", Properties.fReflectivity);

   if (Type.bType == MAP_OBJECT_CELESTIAL::MAP_OBJECT_TYPE_CELESTIAL_STAR)
   {
      Double_Read (j, "fTemperature", dTemperature);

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

      if (Array_Read (*pOrbit, "dv3Axis", d3Axis, 3)  &&  d3Axis[2] >= 0.0  &&  std::fabs (d3Axis[0] * d3Axis[0] + d3Axis[1] * d3Axis[1] + d3Axis[2] * d3Axis[2] - 1.0) <= 1e-6)
      {
         Properties.fBrightness   = static_cast<float> (d3Axis[0]);
         Properties.fReflectivity = static_cast<float> (d3Axis[1]);
      }
   }

   if (pResource)
   {
      Integer_Read (*pResource, "qwResource", nResource);
      sReference = Text (*pResource, "sReference");
   }
   if (Member (j, "sAttachment"))
      sReference = Text (j, "sAttachment");

   Integer_Read (j, "nChildren", nChildren);

   pModelIO->Name (RMAP::CORE::UTILS::UTF8_to_Wchar (Text (j, "wsName").c_str ()));
   pModelIO->Type (Type);
   pModelIO->Owner (Owner);
   pModelIO->Resource (static_cast<uint64_t> (nResource), pResource ? Text (*pResource, "sName") : std::string (), sReference);
   pModelIO->Transform (Transform);
   pModelIO->Orbit_Spin (Orbit_Spin);
   pModelIO->Bound (Bound);
   pModelIO->Properties (Properties);
   pModelIO->Children (nChildren > 0 ? static_cast<uint32_t> (nChildren) : 0);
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
