/*******************************************************************************************************************************
**                                                                                                                            **
**                                      MVRP_RP1_Core_cpp : Source_IO_Object.cpp                                              **
**                                                                                                                            **
********************************************************************************************************************************
**                              Copyright 2014-2024 Metaversal Corporation. All rights reserved.                              **
*******************************************************************************************************************************/

#include "pch.h"

using namespace RMAP::MAP;

/*******************************************************************************************************************************
**                                                   Convert                                                                  **
*******************************************************************************************************************************/

void Convert_DCOORD (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["bCoord"]  = jRequest_In["pCoord"]["bCoord"];
   jRequest_Out["dA"]      = jRequest_In["pCoord"]["dA"];
   jRequest_Out["dB"]      = jRequest_In["pCoord"]["dB"];
   jRequest_Out["dC"]      = jRequest_In["pCoord"]["dC"];
}

// RMCOMMON =============================================================

void Convert_RMCOMMON_BOUND (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Bound_dX"] = jRequest_In["pBound"]["dX"];
   jRequest_Out["Bound_dY"] = jRequest_In["pBound"]["dY"];
   jRequest_Out["Bound_dZ"] = jRequest_In["pBound"]["dZ"];
}

void Convert_RMCOMMON_ORBIT_SPIN (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Orbit_Spin_dttxPeriod"] = jRequest_In["pOrbit_Spin"]["dttxPeriod"];
   jRequest_Out["Orbit_Spin_dttxOrigin"] = jRequest_In["pOrbit_Spin"]["dttxOrigin"];
   jRequest_Out["Orbit_Spin_dA"]         = jRequest_In["pOrbit_Spin"]["dA"];
   jRequest_Out["Orbit_Spin_dB"]         = jRequest_In["pOrbit_Spin"]["dB"];
}

void Convert_RMCOMMON_RESOURCE (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Resource_qwResource"] = jRequest_In["pResource"]["qwResource"];
   jRequest_Out["Resource_sName"]      = jRequest_In["pResource"]["sName"];
   jRequest_Out["Resource_sReference"] = jRequest_In["pResource"]["sReference"];
}

void Convert_RMCOMMON_OWNER (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Owner_twRPersonaIx"] = jRequest_In["pOwner"]["twRPersonaIx"];
}

void Convert_RMCOMMON_TYPE (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Type_bType"] = jRequest_In["pType"]["bType"];
   jRequest_Out["Type_bSubtype"] = jRequest_In["pType"]["bSubtype"];
   jRequest_Out["Type_bFiction"] = jRequest_In["pType"]["bFiction"];
   jRequest_Out["Type_bMovable"] = jRequest_In["pType"]["bMovable"];
}

void Convert_RMCOMMON_TRANSFORM (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Transform_Position_dX"] = jRequest_In["pTransform"]["vPosition"]["dX"];
   jRequest_Out["Transform_Position_dY"] = jRequest_In["pTransform"]["vPosition"]["dY"];
   jRequest_Out["Transform_Position_dZ"] = jRequest_In["pTransform"]["vPosition"]["dZ"];

   jRequest_Out["Transform_Rotation_dX"] = jRequest_In["pTransform"]["qRotation"]["dX"];
   jRequest_Out["Transform_Rotation_dY"] = jRequest_In["pTransform"]["qRotation"]["dY"];
   jRequest_Out["Transform_Rotation_dZ"] = jRequest_In["pTransform"]["qRotation"]["dZ"];
   jRequest_Out["Transform_Rotation_dW"] = jRequest_In["pTransform"]["qRotation"]["dW"];

   jRequest_Out["Transform_Scale_dX"] = jRequest_In["pTransform"]["vScale"]["dX"];
   jRequest_Out["Transform_Scale_dY"] = jRequest_In["pTransform"]["vScale"]["dY"];
   jRequest_Out["Transform_Scale_dZ"] = jRequest_In["pTransform"]["vScale"]["dZ"];
}

// RMCObject =============================================================

void Convert_RMCOBJECT_NAME (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Name_wsRMCObjectId"] = jRequest_In["pName"]["wsRMCObjectId"];
}

void Convert_RMCOBJECT_PROPERTIES (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Properties_fMass"]          = jRequest_In["pProperties"]["fMass"];
   jRequest_Out["Properties_fGravity"]       = jRequest_In["pProperties"]["fGravity"];
   jRequest_Out["Properties_fColor"]         = jRequest_In["pProperties"]["fColor"];
   jRequest_Out["Properties_fBrightness"]    = jRequest_In["pProperties"]["fBrightness"];
   jRequest_Out["Properties_fReflectivity"]  = jRequest_In["pProperties"]["fReflectivity"];
}

// RMTObject =============================================================

void Convert_RMTOBJECT_NAME (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Name_wsRMTObjectId"] = jRequest_In["pName"]["wsRMTObjectId"];
}

void Convert_RMTOBJECT_PROPERTIES (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Properties_bLockToGround"]  = jRequest_In["pProperties"]["bLockToGround"];
   jRequest_Out["Properties_bYouth"]         = jRequest_In["pProperties"]["bYouth"];
   jRequest_Out["Properties_bAdult"]         = jRequest_In["pProperties"]["bAdult"];
   jRequest_Out["Properties_bAvatar"]        = jRequest_In["pProperties"]["bAvatar"];
}

// RMPObject =============================================================

void Convert_RMPOBJECT_NAME (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Name_wsRMPObjectId"] = jRequest_In["pName"]["wsRMPObjectId"];
}

// RMRoot =============================================================

void Convert_RMROOT_NAME (ordered_json& jRequest_Out, const ordered_json& jRequest_In)
{
   jRequest_Out["Name_wsRMRootId"] = jRequest_In["pName"]["wsRMRootId"];
}

/*******************************************************************************************************************************
**                                                   Json                                                                     **
*******************************************************************************************************************************/

const ordered_json* Json_Member (const ordered_json& j, const char* sKey)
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

const ordered_json* Json_Group (const ordered_json& j, const char* sKey)
{
   const ordered_json* pResult = Json_Member (j, sKey);

   return (pResult  &&  pResult->is_object ()) ? pResult : NULL;
}

std::string Json_Text (const ordered_json& j, const char* sKey)
{
   const ordered_json* pValue = Json_Member (j, sKey);

   return (pValue  &&  pValue->is_string ()) ? pValue->get<std::string> () : std::string ();
}

void Json_Double_Read (const ordered_json& j, const char* sKey, double& dValue)
{
   const ordered_json* pValue = Json_Member (j, sKey);

   if (pValue  &&  pValue->is_number ())
      dValue = pValue->get<double> ();
}

void Json_Float_Read (const ordered_json& j, const char* sKey, float& fValue)
{
   const ordered_json* pValue = Json_Member (j, sKey);

   if (pValue  &&  pValue->is_number ())
      fValue = pValue->get<float> ();
}

void Json_Integer_Read (const ordered_json& j, const char* sKey, int64_t& nValue)
{
   const ordered_json* pValue = Json_Member (j, sKey);

   if (pValue  &&  pValue->is_number_integer ())
      nValue = pValue->get<int64_t> ();
   else if (pValue  &&  pValue->is_number ())
      nValue = static_cast<int64_t> (pValue->get<double> ());
}

uint8_t Json_Byte_Read (const ordered_json& j, const char* sKey)
{
   int64_t nValue = 0;

   Json_Integer_Read (j, sKey, nValue);

   return (nValue >= 0  &&  nValue <= 255) ? static_cast<uint8_t> (nValue) : 0;
}

// An array of exactly nCount numbers.
bool Json_Array_Read (const ordered_json& j, const char* sKey, double* pd, size_t nCount)
{
   const ordered_json* pValue  = Json_Member (j, sKey);
   bool                bResult = pValue  &&  pValue->is_array ()  &&  pValue->size () == nCount;

   for (size_t n = 0; bResult  &&  n < nCount; n++)
      bResult = (*pValue)[n].is_number ();

   for (size_t n = 0; bResult  &&  n < nCount; n++)
      pd[n] = (*pValue)[n].get<double> ();

   return bResult;
}

/*******************************************************************************************************************************
**                                                   CLASS (IO_OBJECT)                                                        **
*******************************************************************************************************************************/

IO_OBJECT::IO_OBJECT (RMAP::CORE::MEM::SOURCE::REFERENCE* pReference, RMAP::CORE::CLIENT* pClient) :
   RMAP::SVC_SOCKETIO::IO_OBJECT (pReference, pClient)
{
}

IO_OBJECT::~IO_OBJECT ()
{
}

void IO_OBJECT::ClearGroup (const ordered_json& jChange, std::initializer_list<const char*> asKey)
{
   ordered_json& jData  = GetData ();
   bool          bGroup = false;

   for (const char* sKey : asKey)
      bGroup = bGroup  ||  jChange.contains (sKey);

   if (bGroup  &&  jData.is_object ())
   {
      for (const char* sKey : asKey)
         jData.erase (sKey);
   }
}

// An object whose text is not JSON is skipped; one bad row must not lose the
// rest of the response.
static bool Object_Parse (const ordered_json& jRow, ordered_json& jObject)
{
   bool bResult = false;
   auto it      = jRow.is_object () ? jRow.find ("Object") : jRow.end ();

   if (it != jRow.end ()  &&  it->is_string ())
   {
      try
      {
         jObject = ordered_json::parse (it->get<std::string> ());
         bResult = true;
      }
      catch (const ordered_json::parse_error&)
      {
      }
   }

   return bResult;
}

void IO_OBJECT::ParseResponse (ordered_json& jResponse, ordered_json& jResult)
{
   ordered_json jObject;

   if (jResponse["aResultSet"].is_array ()  &&  jResponse["aResultSet"].size () > 0  &&  jResponse["aResultSet"][0].is_array ()  &&  jResponse["aResultSet"][0].size () > 0  &&  Object_Parse (jResponse["aResultSet"][0][0], jObject))
      jResult["Parent"] = jObject;

   jResult["aChild"] = ordered_json::array ();
   for (size_t i = 1; i < jResponse["aResultSet"].size (); i++)
   {
      ordered_json jChildRow = ordered_json::array ();

      for (size_t j = 0; j < jResponse["aResultSet"][i].size (); j++)
      {
         if (Object_Parse (jResponse["aResultSet"][i][j], jObject))
            jChildRow.push_back (jObject);
      }

      jResult["aChild"].push_back (jChildRow);
   }
}

void IO_OBJECT::Response (RMAP::CORE::CLIENT::IACTION* pIAction)
{
   OBJECTHEAD ObjectHead;
   RMAP::SVC_SOCKETIO::CLIENT::IACTION* pIActionIO = dynamic_cast<RMAP::SVC_SOCKETIO::CLIENT::IACTION*> (pIAction);
   RMAP::SVC_SOCKETIO::CLIENT* pClientIO = dynamic_cast<RMAP::SVC_SOCKETIO::CLIENT*> (pClient ());

   ordered_json& jResponse = pIActionIO->GetResponse ();

   if (pIActionIO->IsSuccess ())
   {
      ordered_json jResult;

      ParseResponse (jResponse, jResult);

      ordered_json jSelf = jResult["Parent"]["ObjectHead"]["Self"];

      RMAP::CORE::MEM::OBJECTBANK* pObjectBank = (jSelf["wClass"].is_number_integer ()  &&  jSelf["twObjectIx"].is_number_integer ()) ? pClientIO->pMem ()->ObjectBank (jSelf["wClass"].get<uint16_t> ()) : NULL;
      SOURCE* pObject;

      if (pObjectBank != NULL)
      {
         if ((pObject = pObjectBank->Get (NULL, jSelf["twObjectIx"].get<uint64_t> ())) != NULL)
         {
            pObject->Recovering ();

            pClientIO->Object_Recover (jResult["Parent"]);

            for (const auto& item : jResult["aChild"])
            {
               if (item.is_array () && item.size ())
               {
                  for (const auto& itemObj : item)
                  {
                     ordered_json jItem = itemObj;

                     pClientIO->Object_Recover (jItem);
                  }
               }
            }

            pObject->Recovered ();
         }
      }
   }

   // This is deleted in MVIO after Response is processed.
   //delete pIAction;
}

/******************************************************************************************************************************/
