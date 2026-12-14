/*******************************************************************************************************************************
**                                                                                                                            **
**                                            MVRP_cpp : Map_Object_Celestial.cpp                                             **
**                                                                                                                            **
********************************************************************************************************************************
**                              Copyright 2014-2026 Metaversal Corporation. All rights reserved.                              **
*******************************************************************************************************************************/

#include "pch.h"

using namespace RMAP::MAP;

/*******************************************************************************************************************************
**                                                     CLASS (MAP_OBJECT_CELESTIAL)                                           **
*******************************************************************************************************************************/

// The celestial contract. Time is TT ticks (1/64 s) since J2000.0. With R the
// reference axes a row is measured in -- its parent's R when the parent is a
// system, otherwise the parent's whole world orientation -- a row's world
// transform is:
//    system   q = R * O (t),  p = parent p + R * O (t) * ellipse (t)
//    body     q = R * B (t),  p = parent p
//    surface  q = R * Rz (spin (t)),  p = parent p
// A system's orbit turning is not passed to its children, so as a local
// transform (world = parent * local) a system reports its orbit position and an
// identity rotation, and its children are measured in exactly R. A body reports
// B (t) and no offset. A system with a period but no ellipse (dA = dB = 0) spins
// like a surface: q = R * Rz (spin (t)), p = parent p + R * Rz (spin (t)) *
// Transform.Position, so its children turn with it. A system with dtxPeriod = 0
// does not move: its Transform.Position is a plain offset in R.
//
// Types up to and including star systems, and satellites and transports, keep
// the older reading: Transform.Position is an offset, Transform.Rotation a fixed
// orientation passed to the children, and an orbit (dA and dtxPeriod set) lies in
// the Transform.Rotation plane.

MAP_OBJECT_CELESTIAL::MAP_OBJECT_CELESTIAL (uint16_t wClass, uint64_t twObjectIx, const MAP_OBJECT_POD& Pod) :
   MAP_OBJECT (wClass, twObjectIx, Pod),
   m_bCounterweight (false),
   m_ttCounterweight (0),
   m_nCounterweight (0),
   m_vCounterweight { 0.0, 0.0, 0.0 }
{
}

MAP_OBJECT_CELESTIAL::~MAP_OBJECT_CELESTIAL ()
{
}

// A system that carries an orbit and passes its reference axes, not its orbit
// turning, to its children.
bool MAP_OBJECT_CELESTIAL::IsSystem () const
{
   uint8_t bType = m_POD.Type.bType;

   return (bType == MAP_OBJECT_TYPE_CELESTIAL_PLANETSYSTEM
       ||  bType == MAP_OBJECT_TYPE_CELESTIAL_MOONSYSTEM
       ||  bType == MAP_OBJECT_TYPE_CELESTIAL_DEBRISSYSTEM
       ||  bType == MAP_OBJECT_TYPE_CELESTIAL_SATELLITESYSTEM);
}

// A body: sits at its parent's origin, oriented by B (t).
bool MAP_OBJECT_CELESTIAL::IsBody () const
{
   uint8_t bType = m_POD.Type.bType;

   return (bType == MAP_OBJECT_TYPE_CELESTIAL_STAR
       ||  bType == MAP_OBJECT_TYPE_CELESTIAL_PLANET
       ||  bType == MAP_OBJECT_TYPE_CELESTIAL_MOON
       ||  bType == MAP_OBJECT_TYPE_CELESTIAL_DEBRIS);
}

// A system whose origin is its barycentre, so its children are shifted by its
// counterweight (see Counterweight).
bool MAP_OBJECT_CELESTIAL::IsCounterweight () const
{
   return (m_POD.Type.bType == MAP_OBJECT_TYPE_CELESTIAL_STARSYSTEM  ||  IsSystem ());
}

bool MAP_OBJECT_CELESTIAL::HasOrbit () const
{
   return (!IsBody ()  &&  m_POD.Type.bType != MAP_OBJECT_TYPE_CELESTIAL_SURFACE  &&  m_POD.Orbit.Celestial.dA != 0.0  &&  m_POD.Orbit.Celestial.dtxPeriod != 0);
}

// A system with a period but no ellipse: it spins about +Z like a surface.
bool MAP_OBJECT_CELESTIAL::HasSpin () const
{
   return (IsSystem ()  &&  m_POD.Orbit.Celestial.dtxPeriod != 0  &&  m_POD.Orbit.Celestial.dA == 0.0  &&  m_POD.Orbit.Celestial.dB == 0.0);
}

// The spin angle about +Z (Z-up world) at ttNow. ttNow is TT ticks (1/64 s)
// since J2000.0, and the spin phase is frac ((dtxOrigin + ttNow) / dtxPeriod),
// taken in whole ticks so it stays exact at any date. A negative period turns
// the other way (retrograde); no period is no turn.
double MAP_OBJECT_CELESTIAL::SpinAngle (int64_t ttNow) const
{
   double  dAngle        = 0.0;
   int64_t dtxSpinPeriod = m_POD.Orbit.Celestial.dtxPeriod;

   if (dtxSpinPeriod != 0)
   {
      int64_t dtxAbs  = dtxSpinPeriod < 0 ? -dtxSpinPeriod : dtxSpinPeriod;
      int64_t dtxSpin = ((m_POD.Orbit.Celestial.dtxOrigin + ttNow) % dtxAbs + dtxAbs) % dtxAbs;

      dAngle = (static_cast<double> (dtxSpin) / static_cast<double> (dtxAbs)) * TWO_PI;
      if (dtxSpinPeriod < 0)
         dAngle = -dAngle;
   }

   return dAngle;
}

// A ring is a debris body sitting directly on a planet or moon body, with no
// system between, so it never orbits: it is a flat annulus in the body's
// equatorial (XY) plane, centred on the body, from Orbit.dB (inner radius) to
// Orbit.dA (outer radius), in metres. Its texture is a radial strip whose
// u = 0 column is the inner edge and u = 1 the outer edge.
bool MAP_OBJECT_CELESTIAL::Ring (uint8_t bType_Parent, double& dInner, double& dOuter) const
{
   bool bRing = (m_POD.Type.bType == MAP_OBJECT_TYPE_CELESTIAL_DEBRIS
            &&  (bType_Parent == MAP_OBJECT_TYPE_CELESTIAL_PLANET  ||  bType_Parent == MAP_OBJECT_TYPE_CELESTIAL_MOON)
            &&  m_POD.Orbit.Celestial.dB > 0.0
            &&  m_POD.Orbit.Celestial.dA > m_POD.Orbit.Celestial.dB);

   dInner = bRing ? m_POD.Orbit.Celestial.dB : 0.0;
   dOuter = bRing ? m_POD.Orbit.Celestial.dA : 0.0;

   return bRing;
}

void MAP_OBJECT_CELESTIAL::Position (int64_t ttNow, double& dX, double& dY, double& dZ) const
{
   ORBIT_POSITION pos;

   if (IsBody ())
   {
      dX = 0.0;
      dY = 0.0;
      dZ = 0.0;
   }
   else if (PositionAtTick (ttNow, pos))
   {
      dX = pos.dX;
      dY = pos.dY;
      dZ = pos.dZ;
   }
   else if (HasSpin ())
   {
      double dAngle = SpinAngle (ttNow);
      double dCos   = std::cos (dAngle);
      double dSin   = std::sin (dAngle);

      dX = dCos * m_POD.Transform.d3Position[0] - dSin * m_POD.Transform.d3Position[1];
      dY = dSin * m_POD.Transform.d3Position[0] + dCos * m_POD.Transform.d3Position[1];
      dZ = m_POD.Transform.d3Position[2];
   }
   else
   {
      dX = m_POD.Transform.d3Position[0];
      dY = m_POD.Transform.d3Position[1];
      dZ = m_POD.Transform.d3Position[2];
   }
}

void MAP_OBJECT_CELESTIAL::Rotation (int64_t ttNow, double& dQx, double& dQy, double& dQz, double& dQw) const
{
   uint8_t bType = m_POD.Type.bType;

   if (bType == MAP_OBJECT_TYPE_CELESTIAL_SURFACE  ||  HasSpin ())
   {
      // A surface's diurnal spin about its body's polar axis, or a spinning
      // system's turn about R's +Z.
      double dHalf = SpinAngle (ttNow) * 0.5;

      dQx = 0.0;
      dQy = 0.0;
      dQz = std::sin (dHalf);
      dQw = std::cos (dHalf);
   }
   else if (IsSystem ())
   {
      dQx = 0.0;  dQy = 0.0;  dQz = 0.0;  dQw = 1.0;
   }
   else
   {
      // Transform.Rotation is Q0, the orientation at J2000.0; an unset (all-zero)
      // rotation is identity. A body turns by B (t) = P (w, t) * Q0, P the rotation
      // about w by |w| t, where w is Transform.Position read as an angular velocity
      // (rad/tick, in R). Anything else keeps Q0.
      double eX = m_POD.Transform.d4Rotation[0];
      double eY = m_POD.Transform.d4Rotation[1];
      double eZ = m_POD.Transform.d4Rotation[2];
      double eW = m_POD.Transform.d4Rotation[3];

      if (eW == 0.0  &&  eX == 0.0  &&  eY == 0.0  &&  eZ == 0.0)
         eW = 1.0;

      double dRateX = m_POD.Transform.d3Position[0];
      double dRateY = m_POD.Transform.d3Position[1];
      double dRateZ = m_POD.Transform.d3Position[2];
      double dRate  = std::sqrt (dRateX * dRateX + dRateY * dRateY + dRateZ * dRateZ);

      if (IsBody ()  &&  dRate > 0.0)
      {
         double dHalf    = 0.5 * dRate * static_cast<double> (ttNow);
         double dSinHalf = std::sin (dHalf) / dRate;

         QUAT qRate     = { dRateX * dSinHalf, dRateY * dSinHalf, dRateZ * dSinHalf, std::cos (dHalf) };
         QUAT qComposed = QuatMultiply (qRate, { eX, eY, eZ, eW });

         dQx = qComposed.dX;
         dQy = qComposed.dY;
         dQz = qComposed.dZ;
         dQw = qComposed.dW;
      }
      else
      {
         dQx = eX;  dQy = eY;  dQz = eZ;  dQw = eW;
      }
   }
}

// The orientation of the orbit plane at ttNow, in the reference axes R: the
// ellipse lies in its XY plane with periapsis on +X. For a system:
//    O (t) = F * Rz (node0 + dX t) * Rx (inc0 + dY t) * Rz (arg0 + dZ t)
// Transform.Rotation is Q0 = O (0) and Transform.Position holds the three element
// rates (rad/tick): node, inclination, argument of periapsis. F is the
// shortest-arc rotation taking +Z onto the node axis A, which is read from two
// REAL columns -- A = +Z when fBrightness = fReflectivity = 0, else
// (fBrightness, fReflectivity, sqrt (1 - x^2 - y^2)) -- and (node0, inc0, arg0)
// is the Z-X-Z split of conj (F) * Q0. Anything else that orbits keeps Q0.
MAP_OBJECT::QUAT MAP_OBJECT_CELESTIAL::OrbitOrientation (int64_t ttNow) const
{
   QUAT qOrigin = { m_POD.Transform.d4Rotation[0], m_POD.Transform.d4Rotation[1], m_POD.Transform.d4Rotation[2], m_POD.Transform.d4Rotation[3] };
   QUAT qResult;

   if (qOrigin.dW == 0.0  &&  qOrigin.dX == 0.0  &&  qOrigin.dY == 0.0  &&  qOrigin.dZ == 0.0)
      qOrigin.dW = 1.0;

   if (IsSystem ())
   {
      double dAxisX = m_POD.Properties.Celestial.fBrightness;
      double dAxisY = m_POD.Properties.Celestial.fReflectivity;
      double dAxisZ = std::sqrt (std::max (0.0, 1.0 - dAxisX * dAxisX - dAxisY * dAxisY));
      double dSinA  = std::sqrt (dAxisX * dAxisX + dAxisY * dAxisY);
      QUAT   qFrame = { 0.0, 0.0, 0.0, 1.0 };

      if (dSinA > 0.0)
      {
         double dHalf    = 0.5 * std::atan2 (dSinA, dAxisZ);
         double dSinHalf = std::sin (dHalf) / dSinA;

         qFrame = { -dAxisY * dSinHalf, dAxisX * dSinHalf, 0.0, std::cos (dHalf) };
      }

      QUAT qLocal = QuatMultiply ({ -qFrame.dX, -qFrame.dY, -qFrame.dZ, qFrame.dW }, qOrigin);
      VEC3 vNormal = RotateByQuat (qLocal.dX, qLocal.dY, qLocal.dZ, qLocal.dW, 0.0, 0.0, 1.0);
      VEC3 vX      = RotateByQuat (qLocal.dX, qLocal.dY, qLocal.dZ, qLocal.dW, 1.0, 0.0, 0.0);
      double dSinI = std::sqrt (vNormal.dX * vNormal.dX + vNormal.dY * vNormal.dY);
      double dNode;
      double dInc;
      double dArg;

      if (dSinI > 0.0)
      {
         double dNodeX = -vNormal.dY / dSinI;
         double dNodeY =  vNormal.dX / dSinI;

         dNode = std::atan2 (dNodeY, dNodeX);
         dInc  = std::atan2 (dSinI, vNormal.dZ);
         dArg  = std::atan2 (vNormal.dX * dNodeY * vX.dZ - vNormal.dY * dNodeX * vX.dZ + vNormal.dZ * (dNodeX * vX.dY - dNodeY * vX.dX), dNodeX * vX.dX + dNodeY * vX.dY);
      }
      else if (vNormal.dZ > 0.0)
      {
         dNode = 0.0;
         dInc  = 0.0;
         dArg  = std::atan2 (vX.dY, vX.dX);
      }
      else
      {
         dNode = 0.0;
         dInc  = PI;
         dArg  = std::atan2 (-vX.dY, vX.dX);
      }

      double dTick = static_cast<double> (ttNow);

      dNode += m_POD.Transform.d3Position[0] * dTick;
      dInc  += m_POD.Transform.d3Position[1] * dTick;
      dArg  += m_POD.Transform.d3Position[2] * dTick;

      QUAT qNode = { 0.0, 0.0, std::sin (0.5 * dNode), std::cos (0.5 * dNode) };
      QUAT qInc  = { std::sin (0.5 * dInc), 0.0, 0.0, std::cos (0.5 * dInc) };
      QUAT qArg  = { 0.0, 0.0, std::sin (0.5 * dArg), std::cos (0.5 * dArg) };

      qResult = QuatMultiply (qFrame, QuatMultiply (qNode, QuatMultiply (qInc, qArg)));
   }
   else
      qResult = qOrigin;

   return qResult;
}

// The point on the orbit ellipse at eccentric anomaly dE, in the orbit plane:
// periapsis on +X, sweeping toward +Y as E grows.
MAP_OBJECT::VEC3 MAP_OBJECT_CELESTIAL::Ellipse (double dE) const
{
   double dA   = m_POD.Orbit.Celestial.dA;
   double dB   = m_POD.Orbit.Celestial.dB;
   double dEcc = (dA != 0.0) ? std::sqrt (std::max (0.0, 1.0 - (dB * dB) / (dA * dA))) : 0.0;

   return { dA * (std::cos (dE) - dEcc), dB * std::sin (dE), 0.0 };
}

// The orbit position at ttNow in the reference axes, O (t) * ellipse (E), with E
// solving Kepler's equation for M = 2 pi frac ((dtxOrigin + t) / dtxPeriod), taken
// in whole ticks so it stays exact at any date.
bool MAP_OBJECT_CELESTIAL::PositionAtTick (int64_t ttNow, ORBIT_POSITION& out) const
{
   bool bResult = false;

   if (HasOrbit ())
   {
      double  dA        = m_POD.Orbit.Celestial.dA;
      double  dB        = m_POD.Orbit.Celestial.dB;
      double  dEcc      = std::sqrt (std::max (0.0, 1.0 - (dB * dB) / (dA * dA)));
      int64_t dtxPeriod = m_POD.Orbit.Celestial.dtxPeriod;

      int64_t dtxInOrbit = ((m_POD.Orbit.Celestial.dtxOrigin + ttNow) % dtxPeriod + dtxPeriod) % dtxPeriod;
      double  dM         = (static_cast<double> (dtxInOrbit) / static_cast<double> (dtxPeriod)) * TWO_PI;
      double  dE         = SolveKepler (dM, dEcc);

      VEC3 vPosition = OrbitTrailPoint (dE, OrbitOrientation (ttNow));

      out.dX = vPosition.dX;
      out.dY = vPosition.dY;
      out.dZ = vPosition.dZ;
      out.dE = dE;

      bResult = true;
   }

   return bResult;
}

// A point on the orbit at eccentric anomaly dE, turned by qOrbit (see
// OrbitOrientation), in the reference axes.
MAP_OBJECT::VEC3 MAP_OBJECT_CELESTIAL::OrbitTrailPoint (double dE, const QUAT& qOrbit) const
{
   VEC3 vEllipse = Ellipse (dE);

   return RotateByQuat (qOrbit.dX, qOrbit.dY, qOrbit.dZ, qOrbit.dW, vEllipse.dX, vEllipse.dY, vEllipse.dZ);
}

// The shift that puts this system's origin at its barycentre. Orbital elements
// are primary-centric (heliocentric for planets, planet-centric for moons), so
// the primary sits at s = -sum (m_i r_i) / M, where r_i is each massive child
// system's position (Position, before any spread) and M is the system's whole
// mass: its own fMass, else the sum of its children's. Every child -- the primary
// and each child system -- is shifted by s, so every primary-relative vector
// (the Sun's direction from Earth, the Moon's from Earth) stays exact. fnChild
// returns child n of nChild (or nullptr). The result is cached for the last
// (ttNow, nChild), so a frame computes it once however many children ask.
void MAP_OBJECT_CELESTIAL::Counterweight (int64_t ttNow, uint32_t nChild, const CHILD_FN& fnChild, VEC3& vShift) const
{
   std::lock_guard<std::mutex> lock (m_mxCounterweight);

   if (!m_bCounterweight  ||  m_ttCounterweight != ttNow  ||  m_nCounterweight != nChild)
   {
      double dMomentX = 0.0;
      double dMomentY = 0.0;
      double dMomentZ = 0.0;
      double dMass    = 0.0;

      for (uint32_t n = 0; n < nChild; n++)
      {
         const MAP_OBJECT* pChild = fnChild (n);

         if (pChild  &&  pChild->m_wClass == MAP_OBJECT_CLASS_CELESTIAL)
         {
            const MAP_OBJECT_CELESTIAL* pCelestial = static_cast<const MAP_OBJECT_CELESTIAL*> (pChild);
            double                      dChild     = pCelestial->m_POD.Properties.Celestial.fMass;

            if (dChild > 0.0)
            {
               dMass += dChild;

               if (pCelestial->IsSystem ())
               {
                  VEC3 vPosition;
                  pCelestial->MAP_OBJECT::Position (ttNow, vPosition);

                  dMomentX += dChild * vPosition.dX;
                  dMomentY += dChild * vPosition.dY;
                  dMomentZ += dChild * vPosition.dZ;
               }
            }
         }
      }

      if (m_POD.Properties.Celestial.fMass > 0.0f)
         dMass = m_POD.Properties.Celestial.fMass;

      if (IsCounterweight ()  &&  dMass > 0.0)
         m_vCounterweight = { -dMomentX / dMass, -dMomentY / dMass, -dMomentZ / dMass };
      else
         m_vCounterweight = { 0.0, 0.0, 0.0 };

      m_bCounterweight  = true;
      m_ttCounterweight = ttNow;
      m_nCounterweight  = nChild;
   }

   vShift = m_vCounterweight;
}

const char* MAP_OBJECT_CELESTIAL::GetTypeName (eTYPE eType)
{
   const char* pcszResult;

   switch (eType)
   {
   case MAP_OBJECT_TYPE_CELESTIAL_NONE:          pcszResult = "none";              break;
   case MAP_OBJECT_TYPE_CELESTIAL_UNIVERSE:      pcszResult = "universe";          break;
   case MAP_OBJECT_TYPE_CELESTIAL_SUPERCLUSTER:  pcszResult = "supercluster";      break;
   case MAP_OBJECT_TYPE_CELESTIAL_GALAXYCLUSTER: pcszResult = "galaxycluster";     break;
   case MAP_OBJECT_TYPE_CELESTIAL_GALAXY:        pcszResult = "galaxy";            break;
   case MAP_OBJECT_TYPE_CELESTIAL_SECTOR:        pcszResult = "sector";            break;
   case MAP_OBJECT_TYPE_CELESTIAL_NEBULA:        pcszResult = "nebula";            break;
   case MAP_OBJECT_TYPE_CELESTIAL_STARCLUSTER:   pcszResult = "starcluster";       break;
   case MAP_OBJECT_TYPE_CELESTIAL_BLACKHOLE:     pcszResult = "blackhole";         break;
   case MAP_OBJECT_TYPE_CELESTIAL_STARSYSTEM:    pcszResult = "starsystem";        break;
   case MAP_OBJECT_TYPE_CELESTIAL_STAR:          pcszResult = "star";              break;
   case MAP_OBJECT_TYPE_CELESTIAL_PLANETSYSTEM:  pcszResult = "planetsystem";      break;
   case MAP_OBJECT_TYPE_CELESTIAL_PLANET:        pcszResult = "planet";            break;
   case MAP_OBJECT_TYPE_CELESTIAL_MOONSYSTEM:    pcszResult = "moonsystem";        break;
   case MAP_OBJECT_TYPE_CELESTIAL_MOON:          pcszResult = "moon";              break;
   case MAP_OBJECT_TYPE_CELESTIAL_DEBRISSYSTEM:  pcszResult = "debrissystem";      break;
   case MAP_OBJECT_TYPE_CELESTIAL_DEBRIS:        pcszResult = "debris";            break;
   case MAP_OBJECT_TYPE_CELESTIAL_SATELLITESYSTEM: pcszResult = "satellitesystem"; break;
   case MAP_OBJECT_TYPE_CELESTIAL_SATELLITE:     pcszResult = "satellite";         break;
   case MAP_OBJECT_TYPE_CELESTIAL_TRANSPORT:     pcszResult = "transport";         break;
   case MAP_OBJECT_TYPE_CELESTIAL_SURFACE:       pcszResult = "surface";           break;

   default:
      pcszResult = "";
   }

   return pcszResult;
}

/*******************************************************************************
**  Modifiers
*******************************************************************************/

void MAP_OBJECT_CELESTIAL::Orbit_Spin (const MAP_OBJECT_ORBIT_CELESTIAL& _Orbit_Spin)&
{
   m_POD.Orbit.Celestial = _Orbit_Spin;
}

void MAP_OBJECT_CELESTIAL::Properties (const MAP_OBJECT_PROPERTIES_CELESTIAL& _Properties)&
{
   m_POD.Properties.Celestial = _Properties;
}
