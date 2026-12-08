/******************************************************************************
 *                 SOFA, Simulation Open-Framework Architecture                *
 *                    (c) 2006 INRIA, USTL, UJF, CNRS, MGH                     *
 *                                                                             *
 * This program is free software; you can redistribute it and/or modify it     *
 * under the terms of the GNU General Public License as published by the Free  *
 * Software Foundation; either version 2 of the License, or (at your option)   *
 * any later version.                                                          *
 *                                                                             *
 * This program is distributed in the hope that it will be useful, but WITHOUT *
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or       *
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for    *
 * more details.                                                               *
 *                                                                             *
 * You should have received a copy of the GNU General Public License along     *
 * with this program. If not, see <http://www.gnu.org/licenses/>.              *
 *******************************************************************************
 * Authors: The SOFA Team and external contributors (see Authors.txt)          *
 *                                                                             *
 * Contact information: contact@sofa-framework.org                             *
 ******************************************************************************/


#include <SofaImGui/models/guidata/EffectorGUIData.h>


namespace sofaimgui::models::guidata
{

void EffectorGUIData::initFromEffector(softrobots::behavior::SoftRobotsBaseConstraint::SPtr effector)
{
    if (effector)
    {
        sofa::core::behavior::BaseMechanicalState::SPtr TCPTargetBaseMeca = nullptr;

        if (auto effectorIndices = effector->findData("indices"))
            m_indices = std::make_shared<OwnedBaseData>(effectorIndices, false);
        else
            m_validState = false;

        if (auto effectorWeights = effector->findData("weight"))
            m_weights = std::make_shared<OwnedBaseData>(effectorWeights, false);
        else
            m_validState = false;

        if (auto effectorDirection = effector->findData("useDirections"))
            m_useDirections = std::make_shared<OwnedBaseData>(effectorDirection, false);
        else
            m_validState = false;

        auto effectorGoal = effector->findData("effectorGoal");
        if (effectorGoal)
        {
            if (auto parent = effectorGoal->getParent())
            {
                TCPTargetBaseMeca = dynamic_cast<sofa::core::behavior::BaseMechanicalState*>(parent->getOwner());
            }
            else
            {
                msg_error("GUI") << "Effector should have an effectorGoal";
                m_validState = false;
            }

            if (m_validState)
            {
                sofa::core::BaseData* position = TCPTargetBaseMeca->findData("position");
                m_target = std::make_shared<OwnedBaseData>(position, false);
                sofa::core::BaseData* positionInit = position->getNewInstance();
                positionInit->copyValueFrom(position);
                m_targetInit = std::make_shared<OwnedBaseData>(positionInit, true);
            }
        }
        else
            m_validState = false;
    }
    else
        m_validState = false;
}

sofa::Index EffectorGUIData::getEffectorIndex(const sofa::Index& index)
{
    if (!OwnedBaseData::isDataValid(m_indices))
        return 0;

    return m_indices->getData()->getValueTypeInfo()->getIntegerValue(m_indices->getData()->getValueVoidPtr(), index);
}

sofa::defaulttype::Rigid3Types::Coord EffectorGUIData::getTCPPosition()
{
    if (!isValid())
        return sofa::defaulttype::Rigid3Types::Coord();

    auto dposition = static_cast<sofa::Data<VecCoord>*>(m_data->getData());
    return dposition->getValue()[getEffectorIndex(0)];
}

sofa::defaulttype::Rigid3Types::Coord EffectorGUIData::getTCPTargetInitPosition()
{
    if (!OwnedBaseData::isDataValid(m_targetInit))
        return sofa::defaulttype::Rigid3Types::Coord();

    auto dposition = static_cast<sofa::Data<VecCoord>*>(m_targetInit->getData());
    return dposition->getValue()[getEffectorIndex(0)];
}

sofa::defaulttype::Rigid3Types::Coord EffectorGUIData::getTCPTargetPosition()
{
    if (!OwnedBaseData::isDataValid(m_target))
        return sofa::defaulttype::Rigid3Types::Coord();

    auto dposition = static_cast<sofa::Data<VecCoord>*>(m_target->getData());
    return dposition->getValue()[getEffectorIndex(0)];
}

void EffectorGUIData::getTCPTargetPosition(double &x, double &y, double &z, double &rx, double &ry, double &rz, bool doPreventFlip)
{
    if (OwnedBaseData::isDataValid(m_target))
    {
        auto dposition = static_cast<sofa::Data<VecCoord>*>(m_target->getData());
        RigidCoord position = sofa::helper::getReadAccessor(*dposition)[getEffectorIndex(0)];
        x = position[0];
        y = position[1];
        z = position[2];

        sofa::type::Quat<SReal> q(position[3], position[4], position[5], position[6]);
        sofa::type::Vec3 rotation = q.toEulerVector();

        if (doPreventFlip)
        {
            // Because we are recovering the TCP target from its quaternion, we lose the number of windings (2Pi) we had in the sliders
            // To avoid shifting angles in the GUI sliders, we need to compute back the original Euler angles in the GUI that lead to the current TCP rotation.
            // There are two cases: the original is a multiple of 2*Pi or the original is the Euler equivalent. We will take the closest to the current.
            auto wrap2Pi = [](double angle, double target) -> SReal {
                double two_pi = 2.0 * M_PI;
                return angle + two_pi * std::round((target - angle) / two_pi);
                };

            // Shift each angle by multiples of 2*pi to match (rx, ry, rz)
            sofa::type::Vec3 cand1(
                wrap2Pi(rotation[0], rx),
                wrap2Pi(rotation[1], ry),
                wrap2Pi(rotation[2], rz)
            );

            // Also check the equivalent Euler representation (in case |ry| > pi/2)
            sofa::type::Vec3 cand2(
                wrap2Pi(rotation[0] + M_PI, rx),
                wrap2Pi(M_PI - rotation[1], ry),
                wrap2Pi(rotation[2] + M_PI, rz)
            );

            // Chooses the closest to the original values
            sofa::type::Vec3 orig(rx, ry, rz);
            rotation = ((cand1 - orig).norm2() <= (cand2 - orig).norm2()) ? cand1 : cand2;
        }

        rx = rotation[0];
        ry = rotation[1];
        rz = rotation[2];
    }
}

sofa::defaulttype::Rigid3Types::Coord EffectorGUIData::clampTCPTarget(const double& x, const double& y, const double& z, 
                                                                      const double& rx, const double& ry, const double& rz)
{
    RigidCoord position;
    const auto& initPosition = getTCPTargetInitPosition();
    const double& min = getMin();
    const double& max = getMax();
    position[0] = std::clamp(x, min + initPosition[0], max + initPosition[0]);
    position[1] = std::clamp(y, min + initPosition[1], max + initPosition[1]);
    position[2] = std::clamp(z, min + initPosition[2], max + initPosition[2]);

    sofa::type::Quat<SReal> q = sofa::type::Quat<SReal>::createQuaterFromEuler(sofa::type::Vec3(rx, ry, rz));
    sofa::type::Quat<SReal> qInit = initPosition.getOrientation();
    sofa::type::Quat<SReal> qRelative = q * qInit.inverse();

    sofa::type::Vec3 rotation = qRelative.toEulerVector();

    rotation[0] = std::clamp(rotation[0], m_minRotation, m_maxRotation);
    rotation[1] = std::clamp(rotation[1], m_minRotation, m_maxRotation);
    rotation[2] = std::clamp(rotation[2], m_minRotation, m_maxRotation);

    auto qTCP = getTCPTargetPosition().getOrientation();
    auto qNew = sofa::type::Quat<SReal>::createQuaterFromEuler(rotation);
    // Avoid sign flip of the quaternion
    auto dot = sofa::type::dot(qNew, qTCP);
    if (dot < 0.)
        qNew *= -1.0;

    position = RigidCoord(position.getCenter(), qNew * qInit);

    return position;
}

float EffectorGUIData::preventFlip(const float& rBefore, const float& rAfter)
{
    if (std::abs(rAfter - rBefore) >= 2 * M_PI - std::numeric_limits<float>::epsilon())
    {
        if (rAfter > rBefore)
            return rAfter - 2 * M_PI;

        return rAfter + 2 * M_PI;
    }
    return rAfter;
}

void EffectorGUIData::setTCPTargetPosition(const RigidCoord& position)
{
    if (OwnedBaseData::isDataValid(m_target))
    {
        sofa::type::Vec3 rotation = position.getOrientation().toEulerVector();
        setTCPTargetPosition(position[0], position[1], position[2], rotation[0], rotation[1], rotation[2]);
    }
}

void EffectorGUIData::setTCPTargetPosition(const double &x, const double &y, const double &z, const double &rx, const double &ry, const double &rz)
{
    if (OwnedBaseData::isDataValid(m_target))
    {
        RigidCoord clampedPosition = clampTCPTarget(x, y, z, rx, ry, rz);

        sofa::Data<VecCoord> vposition(sofa::type::vector<RigidCoord>(1, clampedPosition));
        m_target->getData()->copyValueFrom(vposition.getData());
    }
}

bool EffectorGUIData::hasRotation()
{
    return OwnedBaseData::isDataValid(m_useDirections) && m_useDirections->getData()->getValueTypeInfo()->size()==RigidDeriv::total_size;
}

bool EffectorGUIData::hasOneRotationNotFree()
{
    bool hasOneRotationFree = false;
    if(hasRotation())
    {
        auto useDirections = static_cast<sofa::Data<sofa::type::Vec<RigidDeriv::total_size, bool>>*>(m_useDirections->getData());
        auto d = sofa::helper::getReadAccessor(*useDirections);
        hasOneRotationFree = (d[3] || d[4] || d[5]) ;
    }
    return hasOneRotationFree;
}

void EffectorGUIData::getFreeInRotation(bool &freeRoll, bool &freePitch, bool &freeYaw)
{
    if(hasRotation())
    {
        auto duseDirections = static_cast<sofa::Data<sofa::type::Vec<RigidDeriv::total_size, bool>>*>(m_useDirections->getData());
        auto d = sofa::helper::getReadAccessor(*duseDirections);
        freeRoll = !d[3];
        freePitch = !d[4];
        freeYaw = !d[5];
    }
}

void EffectorGUIData::setFreeInRotation(const bool &freeRoll, const bool &freePitch, const bool &freeYaw)
{
    if(hasRotation())
    {
        auto duseDirections = static_cast<sofa::Data<sofa::type::Vec<RigidDeriv::total_size, bool>>*>(m_useDirections->getData());
        auto d = sofa::helper::getWriteAccessor(*duseDirections);
        d[3] = !freeRoll;
        d[4] = !freePitch;
        d[5] = !freeYaw;
    }
}

double EffectorGUIData::getWeight(const sofa::Index& index)
{
    if (!OwnedBaseData::isDataValid(m_weights))
        return 0;

    return m_weights->getData()->getValueTypeInfo()->getScalarValue(m_weights->getData()->getValueVoidPtr(), index);
}

void EffectorGUIData::setWeight(const sofa::Index& index, const double& w)
{
    if (OwnedBaseData::isDataValid(m_weights))
    {
        m_weights->getData()->getValueTypeInfo()->setScalarValue(m_weights->getData()->beginEditVoidPtr(), index, w);
        m_weights->getData()->endEditVoidPtr();
    }
}

}
