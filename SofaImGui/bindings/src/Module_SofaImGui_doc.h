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

#pragma once

namespace sofaimgui::python3::doc
{
    static auto SofaImGui = R"(
        Sofa.ImGui is a Python module that provides bindings for the ImGui library within the SOFA framework. 
        It allows users to set up the GUI from their SOFA Python scene.

        Usage:

        import Sofa.ImGui as MyGui
        MyGui.DashboardWindow.addData(description, data)
         )";

    static auto setIPController = R"(
        [DEPRECATED] Use setInverseProblemSolver instead.

        This method is deprecated, use setInverseProblemSolver, addTCP, and addActuator instead.

        Parameters:
            TCPTargetNode (sofa.simulation.Node): The target node for the TCP.
            TCPNode (sofa.simulation.Node): The node representing the TCP.
            solver (sofa.component.constraint.lagrangian.solver.ConstraintSolverImpl): The constraint solver to be used.
         )";

    static auto setInverseProblemSolver = R"(
        Set the inverse problem solver for piloting TCP from the GUI.

        Parameters:
            solver (sofa.component.constraint.lagrangian.solver.ConstraintSolverImpl): The inverse problem solver to be set.
         )";

    static auto addTCPTarget = R"(
        Add a TCP to pilot from the Move, Program or IO windows.
        From the `constraint` parameter, the target and the effector are automatically retrieved. 
        The target is the effectorGoal in the constraint and the effector is the mechanical state of the context of the constraint.

        Parameters:
            label (str): The label for the TCP.
            constraint (sofa.component.constraint.lagrangian.Constraint): The constraint associated with the TCP.
            min (float): The minimum value for the TCP.
            max (float): The maximum value for the TCP.
            group (str, optional): The group to which the TCP belongs. Default is models.guidata.GUIData.DEFAULTGROUP.
            help (str, optional): Help text for the TCP. Default is an empty string.
            minRotation (float, optional): The minimum rotation value for the TCP. Default is -2 * pi.
            maxRotation (float, optional): The maximum rotation value for the TCP. Default is 2 * pi.
         )";

    static auto clearTCPTargets = R"(
        Clear all added TCPTargets.
    )"

    static auto addActuator = R"(
        Add an actuator to pilot from the Move, Program or IO windows.

        Parameters:
            label (str): The label for the actuator.
            constraint (sofa.component.constraint.lagrangian.Constraint): The constraint associated with the actuator.
            min (float): The minimum value for the actuator.
            max (float): The maximum value for the actuator.
            group (str, optional): The group to which the actuator belongs. Default is models.guidata.GUIData.DEFAULTGROUP.
            help (str, optional): Help text for the actuator. Default is an empty string.
         )";

    static auto clearActuators = R"(
        Clear all added actuators.
    )"

    static auto addAccessoryFeature = R"(
        Add an accessory (e.g. gripper) feature (e.g. opening) to the Move, Program or IO windows.

        Parameters:
            accessoryLabel (str): The label for the accessory.
            featureLabel (str): The label for the feature.
            data (sofa.core.BaseData): The data associated with the feature.
            min (float, optional): The minimum value for the feature. Default is None.
            max (float, optional): The maximum value for the feature. Default is None.
            type (str, optional): The type of the feature. Default is "double".
         )";

    static auto clearAccessoryFeatures = R"(
        Clear all added accessory features.
    )"

    static auto getRobotConnectionToggle = R"(
        Get the value of the GUI simulation/robot connection toggle.

        Returns:
            bool: The current value of the robot connection toggle.
         )";

    static auto setRobotConnectionToggle = R"(
        Set the value of the GUI simulation/robot connection toggle.

        Parameters:
            value (bool): The value to set for the robot connection toggle.
         )";

    
}
