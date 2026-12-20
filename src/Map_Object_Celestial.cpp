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
// Transform.Position, so its children turn with it. A system with dttxPeriod = 0
// does not move: its Transform.Position is a plain offset in R.
//
// Types up to and including star systems, and satellites and transports, keep
// the older reading: Transform.Position is an offset, Transform.Rotation a fixed
// orientation passed to the children, and an orbit (dA and dttxPeriod set) lies in
// the Transform.Rotation plane.

MAP_OBJECT_CELESTIAL::MAP_OBJECT_CELESTIAL (uint16_t wClass, uint64_t twObjectIx, const MAP_OBJECT_POD& Pod) :
   MAP_OBJECT (wClass, twObjectIx, Pod),
   m_bCounterweight (false),
   m_ttCounterweight (0),
   m_nCounterweight (0),
   m_dv3Counterweight { 0.0, 0.0, 0.0 }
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
   return (!IsBody ()  &&  m_POD.Type.bType != MAP_OBJECT_TYPE_CELESTIAL_SURFACE  &&  m_POD.Orbit.Celestial.dA != 0.0  &&  m_POD.Orbit.Celestial.dttxPeriod != 0);
}

// A system with a period but no ellipse: it spins about +Z like a surface.
bool MAP_OBJECT_CELESTIAL::HasSpin () const
{
   return (IsSystem ()  &&  m_POD.Orbit.Celestial.dttxPeriod != 0  &&  m_POD.Orbit.Celestial.dA == 0.0  &&  m_POD.Orbit.Celestial.dB == 0.0);
}

// The spin angle about +Z (Z-up world) at ttNow. ttNow is TT ticks (1/64 s)
// since J2000.0, and the spin phase is frac ((dttxOrigin + ttNow) / dttxPeriod),
// taken in whole ticks so it stays exact at any date. A negative period turns
// the other way (retrograde); no period is no turn.
double MAP_OBJECT_CELESTIAL::SpinAngle (int64_t ttNow) const
{
   double  dAngle         = 0.0;
   int64_t dttxSpinPeriod = m_POD.Orbit.Celestial.dttxPeriod;

   if (dttxSpinPeriod != 0)
   {
      int64_t dttxAbs  = dttxSpinPeriod < 0 ? -dttxSpinPeriod : dttxSpinPeriod;
      int64_t dttxSpin = ((m_POD.Orbit.Celestial.dttxOrigin + ttNow) % dttxAbs + dttxAbs) % dttxAbs;

      dAngle = (static_cast<double> (dttxSpin) / static_cast<double> (dttxAbs)) * ECLIPS3::TWO_PI;
      if (dttxSpinPeriod < 0)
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

ECLIPS3::DPOINT3 MAP_OBJECT_CELESTIAL::Position (int64_t ttNow) const
{
   ECLIPS3::DPOINT3 dp3Position;
   ORBIT_POSITION   pos;

   if (IsBody ())
      dp3Position = { 0.0, 0.0, 0.0 };
   else if (PositionAtTick (ttNow, pos))
      dp3Position = pos.dp3Position;
   else if (HasSpin ())
      dp3Position = ECLIPS3::DQUAT4::Axis_Angle ({ 0.0, 0.0, 1.0 }, SpinAngle (ttNow)).Rotate (MAP_OBJECT::Position (ttNow));
   else
      dp3Position = MAP_OBJECT::Position (ttNow);

   return dp3Position;
}

ECLIPS3::DQUAT4 MAP_OBJECT_CELESTIAL::Rotation (int64_t ttNow) const
{
   ECLIPS3::DQUAT4 dq4Rotation;
   uint8_t         bType = m_POD.Type.bType;

   if (bType == MAP_OBJECT_TYPE_CELESTIAL_SURFACE  ||  HasSpin ())
   {
      // A surface's diurnal spin about its body's polar axis, or a spinning
      // system's turn about R's +Z.
      dq4Rotation = ECLIPS3::DQUAT4::Axis_Angle ({ 0.0, 0.0, 1.0 }, SpinAngle (ttNow));
   }
   else if (IsSystem ())
      dq4Rotation = ECLIPS3::DQUAT4::Identity ();
   else
   {
      // Transform.Rotation is Q0, the orientation at J2000.0; an unset (all-zero)
      // rotation is identity. A body turns by B (t) = P (w, t) * Q0, P the rotation
      // about w by |w| t, where w is Transform.Position read as an angular velocity
      // (rad/tick, in R). Anything else keeps Q0.
      ECLIPS3::DQUAT4   dq4Origin = MAP_OBJECT::Rotation (ttNow);
      ECLIPS3::DVECTOR3 dv3Rate   = MAP_OBJECT::Position (ttNow).Vector ();
      double            dRate     = dv3Rate.Length ();

      if (dq4Origin.Length_Squared () == 0.0)
         dq4Origin = ECLIPS3::DQUAT4::Identity ();

      if (IsBody ()  &&  dRate > 0.0)
         dq4Rotation = ECLIPS3::DQUAT4::Axis_Angle (dv3Rate, dRate * static_cast<double> (ttNow)) * dq4Origin;
      else
         dq4Rotation = dq4Origin;
   }

   return dq4Rotation;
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
ECLIPS3::DQUAT4 MAP_OBJECT_CELESTIAL::OrbitOrientation (int64_t ttNow) const
{
   ECLIPS3::DQUAT4 dq4Origin = MAP_OBJECT::Rotation (ttNow);
   ECLIPS3::DQUAT4 dq4Result;

   if (dq4Origin.Length_Squared () == 0.0)
      dq4Origin = ECLIPS3::DQUAT4::Identity ();

   if (IsSystem ())
   {
      double            dAxisX   = m_POD.Properties.Celestial.fBrightness;
      double            dAxisY   = m_POD.Properties.Celestial.fReflectivity;
      ECLIPS3::DVECTOR3 dv3Axis  = { dAxisX, dAxisY, std::sqrt (std::max (0.0, 1.0 - dAxisX * dAxisX - dAxisY * dAxisY)) };
      ECLIPS3::DQUAT4   dq4Frame = ECLIPS3::DQUAT4::Arc ({ 0.0, 0.0, 1.0 }, dv3Axis);

      ECLIPS3::DQUAT4   dq4Local   = dq4Frame.Conjugate () * dq4Origin;
      ECLIPS3::DVECTOR3 dv3Normal  = dq4Local.Rotate (ECLIPS3::DVECTOR3 { 0.0, 0.0, 1.0 });
      ECLIPS3::DVECTOR3 dv3X       = dq4Local.Rotate (ECLIPS3::DVECTOR3 { 1.0, 0.0, 0.0 });
      double            dSinI      = std::sqrt (dv3Normal.dX * dv3Normal.dX + dv3Normal.dY * dv3Normal.dY);
      double            dNode;
      double            dInc;
      double            dArg;

      if (dSinI > 0.0)
      {
         double dNodeX = -dv3Normal.dY / dSinI;
         double dNodeY =  dv3Normal.dX / dSinI;

         dNode = std::atan2 (dNodeY, dNodeX);
         dInc  = std::atan2 (dSinI, dv3Normal.dZ);
         dArg  = std::atan2 (dv3Normal.dX * dNodeY * dv3X.dZ - dv3Normal.dY * dNodeX * dv3X.dZ + dv3Normal.dZ * (dNodeX * dv3X.dY - dNodeY * dv3X.dX), dNodeX * dv3X.dX + dNodeY * dv3X.dY);
      }
      else if (dv3Normal.dZ > 0.0)
      {
         dNode = 0.0;
         dInc  = 0.0;
         dArg  = std::atan2 (dv3X.dY, dv3X.dX);
      }
      else
      {
         dNode = 0.0;
         dInc  = ECLIPS3::PI;
         dArg  = std::atan2 (-dv3X.dY, dv3X.dX);
      }

      double dTick = static_cast<double> (ttNow);

      dNode += m_POD.Transform.d3Position[0] * dTick;
      dInc  += m_POD.Transform.d3Position[1] * dTick;
      dArg  += m_POD.Transform.d3Position[2] * dTick;

      ECLIPS3::DQUAT4 dq4Node = ECLIPS3::DQUAT4::Axis_Angle ({ 0.0, 0.0, 1.0 }, dNode);
      ECLIPS3::DQUAT4 dq4Inc  = ECLIPS3::DQUAT4::Axis_Angle ({ 1.0, 0.0, 0.0 }, dInc);
      ECLIPS3::DQUAT4 dq4Arg  = ECLIPS3::DQUAT4::Axis_Angle ({ 0.0, 0.0, 1.0 }, dArg);

      dq4Result = dq4Frame * dq4Node * dq4Inc * dq4Arg;
   }
   else
      dq4Result = dq4Origin;

   return dq4Result;
}

// The point on the orbit ellipse at eccentric anomaly dE, in the orbit plane:
// periapsis on +X, sweeping toward +Y as E grows.
ECLIPS3::DPOINT3 MAP_OBJECT_CELESTIAL::Ellipse (double dE) const
{
   double dA   = m_POD.Orbit.Celestial.dA;
   double dB   = m_POD.Orbit.Celestial.dB;
   double dEcc = (dA != 0.0) ? std::sqrt (std::max (0.0, 1.0 - (dB * dB) / (dA * dA))) : 0.0;

   return { dA * (std::cos (dE) - dEcc), dB * std::sin (dE), 0.0 };
}

// The orbit position at ttNow in the reference axes, O (t) * ellipse (E), with E
// solving Kepler's equation for M = 2 pi frac ((dttxOrigin + t) / dttxPeriod), taken
// in whole ticks so it stays exact at any date.
bool MAP_OBJECT_CELESTIAL::PositionAtTick (int64_t ttNow, ORBIT_POSITION& out) const
{
   bool bResult = false;

   if (HasOrbit ())
   {
      double  dA         = m_POD.Orbit.Celestial.dA;
      double  dB         = m_POD.Orbit.Celestial.dB;
      double  dEcc       = std::sqrt (std::max (0.0, 1.0 - (dB * dB) / (dA * dA)));
      int64_t dttxPeriod = m_POD.Orbit.Celestial.dttxPeriod;

      int64_t dttxInOrbit = ((m_POD.Orbit.Celestial.dttxOrigin + ttNow) % dttxPeriod + dttxPeriod) % dttxPeriod;
      double  dM          = (static_cast<double> (dttxInOrbit) / static_cast<double> (dttxPeriod)) * ECLIPS3::TWO_PI;
      double  dE          = SolveKepler (dM, dEcc);

      out.dp3Position = OrbitTrailPoint (dE, OrbitOrientation (ttNow));
      out.dE          = dE;

      bResult = true;
   }

   return bResult;
}

// A point on the orbit at eccentric anomaly dE, turned by dq4Orbit (see
// OrbitOrientation), in the reference axes.
ECLIPS3::DPOINT3 MAP_OBJECT_CELESTIAL::OrbitTrailPoint (double dE, const ECLIPS3::DQUAT4& dq4Orbit) const
{
   return dq4Orbit.Rotate (Ellipse (dE));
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
void MAP_OBJECT_CELESTIAL::Counterweight (int64_t ttNow, uint32_t nChild, const CHILD_FN& fnChild, ECLIPS3::DVECTOR3& dv3Shift) const
{
   std::lock_guard<std::mutex> lock (m_mxCounterweight);

   if (!m_bCounterweight  ||  m_ttCounterweight != ttNow  ||  m_nCounterweight != nChild)
   {
      ECLIPS3::DVECTOR3 dv3Moment = { 0.0, 0.0, 0.0 };
      double            dMass     = 0.0;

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
                  dv3Moment += pCelestial->Position (ttNow).Vector () * dChild;
            }
         }
      }

      if (m_POD.Properties.Celestial.fMass > 0.0f)
         dMass = m_POD.Properties.Celestial.fMass;

      if (IsCounterweight ()  &&  dMass > 0.0)
         m_dv3Counterweight = -dv3Moment / dMass;
      else
         m_dv3Counterweight = { 0.0, 0.0, 0.0 };

      m_bCounterweight  = true;
      m_ttCounterweight = ttNow;
      m_nCounterweight  = nChild;
   }

   dv3Shift = m_dv3Counterweight;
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
