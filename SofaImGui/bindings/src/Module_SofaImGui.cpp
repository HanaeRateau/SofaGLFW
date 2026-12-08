/******************************************************************************
*                 SOFA, Simulation Open-Framework Architecture                *
*                    (c) 2021 INRIA, USTL, UJF, CNRS, MGH                     *
*                                                                             *
* This program is free software; you can redistribute it and/or modify it     *
* under the terms of the GNU Lesser General Public License as published by    *
* the Free Software Foundation; either version 2.1 of the License, or (at     *
* your option) any later version.                                             *
*                                                                             *
* This program is distributed in the hope that it will be useful, but WITHOUT *
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or       *
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License *
* for more details.                                                           *
*                                                                             *
* You should have received a copy of the GNU Lesser General Public License    *
* along with this program. If not, see <http://www.gnu.org/licenses/>.        *
*******************************************************************************
* Contact information: contact@sofa-framework.org                             *
******************************************************************************/

#include "Module_SofaImGui.h"

#include <pybind11/stl.h>
#include <pybind11/cast.h>

#include <Module_SofaImGui_doc.h>
#include <SofaImGui/init.h>
#include <Binding_DashboardWindow.h>
#include <Binding_IOWindow.h>
#include <Binding_MoveWindow.h>
#include <Binding_MyRobotWindow.h>
#include <Binding_PlottingWindow.h>
#include <Binding_ProgramWindow.h>
#include <Binding_SimulationState.h>

#include <sofa/gui/common/GUIManager.h>
#include <sofa/core/behavior/BaseMechanicalState.h>

#include <SofaImGui/ImGuiGUI.h>
#include <SofaImGui/ImGuiGUIEngine.h>
#include <SoftRobots.Inverse/component/solver/QPInverseProblemSolver.h>
#include <sofa/component/constraint/lagrangian/solver/ConstraintSolverImpl.h>

/// Makes an alias for the pybind11 namespace to increase readability.
namespace py { using namespace pybind11; }
using namespace pybind11::literals;

namespace sofaimgui::python3
{

void setInverseProblemSolver(sofa::component::constraint::lagrangian::solver::ConstraintSolverImpl* solver)
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;
    softrobotsinverse::solver::QPInverseProblemSolver::SPtr qpsolver = dynamic_cast<softrobotsinverse::solver::QPInverseProblemSolver*>(solver);

    if (engine && qpsolver)
    {
        engine->m_kinematicsGUIDataManager->setInverseProblemSolver(qpsolver);
    }
}

void addTCPTarget(std::string label,
                    softrobots::behavior::SoftRobotsBaseConstraint *constraint,
                    py::object min,
                    py::object max,
                    const std::string& group,
                    const std::string& help,
                    const double& minRotation,
                    const double& maxRotation)
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
    {
        if (constraint && constraint->m_constraintType == softrobots::behavior::SoftRobotsBaseConstraint::EFFECTOR)
        {
            engine->m_kinematicsGUIDataManager->addTCPTarget(label,
                                                           constraint,
                                                           getDataFromPyObject(min, "float"),
                                                           getDataFromPyObject(max, "float"),
                                                           group,
                                                           help,
                                                           minRotation,
                                                           maxRotation);
        } else {
            msg_error("[addTCPTarget]") << "Expects a PositionEffector component as the second argument.";
        }
    }
}

void clearTCPTargets()
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
    {
        engine->m_kinematicsGUIDataManager->clearTCPTargets();
    }
}

void addActuator(std::string label,
                 softrobots::behavior::SoftRobotsBaseConstraint *constraint,
                 py::object min,
                 py::object max,
                 const std::string &group,
                 const std::string& help)
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
    {
        if(constraint && constraint->m_constraintType == softrobots::behavior::SoftRobotsBaseConstraint::ACTUATOR)
        {
            engine->m_kinematicsGUIDataManager->addActuator(label,
                                                            constraint,
                                                            getDataFromPyObject(min, "float"),
                                                            getDataFromPyObject(max, "float"),
                                                            group,
                                                            help);
        } else {
            msg_error("[addActuator]") << "Expects an Actuator component as the second argument.";
        }
    }
}

void clearActuators()
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
    {
        engine->m_kinematicsGUIDataManager->clearActuators();
    }
}

void addAccessoryFeature(std::string accessoryLabel,
                         std::string featureLabel,
                         py::object data,
                         py::object min,
                         py::object max,
                         std::string type)
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
    {
        if (data)
        {
            engine->m_kinematicsGUIDataManager->addAccessoryFeature(accessoryLabel,
                                                                    featureLabel,
                                                                    getDataFromPyObject(data, type),
                                                                    getDataFromPyObject(min, type),
                                                                    getDataFromPyObject(max, type));
        }
        else
        {
            msg_error("[addAccessoryFeature]") << "Expects a data as the third argument.";
        }
    }
}

void clearAccessoryFeatures()
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
    {
        engine->m_kinematicsGUIDataManager->clearAccessoryFeatures();
    }
}

bool getRobotConnectionToggle()
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
        return engine->getRobotConnection();

    return false;
}

void setRobotConnectionToggle(const bool& robotConnectionToggle)
{
    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;

    if (engine)
        engine->setRobotConnection(robotConnectionToggle);
}

// DEPRECATED
void setIPController(sofa::simulation::Node &TCPTargetNode,
                     sofa::simulation::Node &TCPNode,
                     sofa::component::constraint::lagrangian::solver::ConstraintSolverImpl &solver)
{
    SOFA_UNUSED(TCPTargetNode);
    msg_deprecated("SofaImGui.setIPController") << "This method is deprecated, use setInverseProblemSolver, addTCPTarget, and addActuator instead.";

    ImGuiGUI* gui = ImGuiGUI::getGUI();
    std::shared_ptr<ImGuiGUIEngine> engine = gui? gui->getGUIEngine() : nullptr;
    softrobotsinverse::solver::QPInverseProblemSolver::SPtr qpsolver = dynamic_cast<softrobotsinverse::solver::QPInverseProblemSolver*>(&solver);

    if (engine && qpsolver)
    {
        sofa::simulation::Node::SPtr groot = dynamic_cast<sofa::simulation::Node*>(TCPNode.getRoot());

        sofa::type::vector<softrobotsinverse::constraint::PositionEffector<sofa::defaulttype::Rigid3dTypes> *> effectors;
        groot->getContext()->getObjects(effectors, sofa::core::objectmodel::BaseContext::SearchDirection::SearchRoot);

        for (auto* effector: effectors)
        {
            py::object min = py::cast(-100);
            py::object max = py::cast(100);
            addTCPTarget("TCP Target", effector, min, max, "", "", -3., 3.);
            auto useDirections = effector->d_useDirections.getValue();
            if (useDirections[0] || useDirections[1] || useDirections[2])
                continue;
            break;
        }

        engine->m_kinematicsGUIDataManager->setInverseProblemSolver(qpsolver);
    }
}

PYBIND11_MODULE(ImGui, m)
{
    m.doc() = sofaimgui::python3::doc::SofaImGui;

    // Deprecated
    m.def("setIPController", &setIPController
          , sofaimgui::python3::doc::setIPController);

    m.def("setInverseProblemSolver", &setInverseProblemSolver
          , "solver"_a
          , sofaimgui::python3::doc::setInverseProblemSolver);
    m.def("addTCPTarget", &addTCPTarget
          , "label"_a, "constraint"_a, "min"_a, "max"_a, "group"_a = models::guidata::GUIData::DEFAULTGROUP, "help"_a = ""
          , "minRotation"_a = - 2 * std::numbers::pi, "maxRotation"_a = 2 * std::numbers::pi
          , sofaimgui::python3::doc::addTCPTarget);
    m.def("clearTCPTargets", &clearTCPTargets, sofaimgui::python3::doc::clearTCPTargets);
    m.def("addActuator", &addActuator
          , "label"_a, "constraint"_a, "min"_a, "max"_a, "group"_a = models::guidata::GUIData::DEFAULTGROUP, "help"_a = ""
          , sofaimgui::python3::doc::addActuator);
    m.def("clearActuators", &clearActuators, sofaimgui::python3::doc::clearActuators);
    m.def("addAccessoryFeature", &addAccessoryFeature
          , "accessoryLabel"_a, "featureLabel"_a, "data"_a, "min"_a=py::none(), "max"_a=py::none(),  "type"_a = "double"
          , sofaimgui::python3::doc::addAccessoryFeature);
    m.def("clearAccessoryFeatures", &clearAccessoryFeatures, sofaimgui::python3::doc::clearAccessoryFeatures);
    m.def("getRobotConnectionToggle", &getRobotConnectionToggle
          , sofaimgui::python3::doc::getRobotConnectionToggle);
    m.def("setRobotConnectionToggle", &setRobotConnectionToggle
          , sofaimgui::python3::doc::setRobotConnectionToggle);

    moduleAddDashboardWindow(m);
    moduleAddIOWindow(m);
    moduleAddMoveWindow(m);
    moduleAddMyRobotWindow(m);
    moduleAddPlottingWindow(m);
    moduleAddProgramWindow(m);
    moduleAddSimulationState(m);
}

std::pair<sofa::core::BaseData*, bool> getDataFromPyObject(py::object& obj, std::string type)
{
    if (obj.is_none())
        return std::pair<sofa::core::BaseData*, bool>(nullptr, false);

    if (py::isinstance<sofa::core::objectmodel::BaseData>(obj))
        return std::pair<sofa::core::BaseData*, bool>(py::cast<sofa::core::objectmodel::BaseData*>(obj), false);

    sofa::core::BaseData* data = sofapython3::PythonFactory::createInstance(type);
    if (!obj.is_none() and data)
    {
        sofapython3::PythonFactory::fromPython(data, obj);
        return std::pair<sofa::core::BaseData*, bool>(data, true);
    }

    msg_error("Module_SofaImGui") << "Unable to convert py::object " << obj;
    return std::pair<sofa::core::BaseData*, bool>(nullptr, false);
}

} // namespace sofaimgui::python3
