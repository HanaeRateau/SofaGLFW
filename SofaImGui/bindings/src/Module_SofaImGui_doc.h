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
        It is divided into several submodules, each corresponding to a specific window or functionality within the GUI.

        Usage:
        ```python
            import Sofa.ImGui as MyGui
            
            # Add a TCP target to pilot from the Move, Program or IO windows.
            MyGui.addTCPTarget(label, constraint, min, max, group, help, minRotation, maxRotation)
            MyGui.addActuator(label, constraint, min, max, group, help)

            # Add a data to the Plotting window of the GUI. It will be displayed in a subplot.
            MyGui.PlottingWindow.addData("MydataLabel", data)
        ```
    )";

    static auto setIPController = R"(
        :::info[DEPRECATED]
        Use `Sofa.ImGui.setInverseProblemSolver`, `Sofa.ImGui.addTCPTarget`, and `Sofa.ImGui.addActuator` instead.
        :::

        Parameters:
            TCPTargetNode (Node): The target node for the TCP.
            TCPNode (Node): The node representing the TCP.
            solver (ConstraintSolverImpl): The constraint solver to be used.
    )";

    static auto setInverseProblemSolver = R"(
        Set the inverse problem solver for piloting TCP from the GUI.

        Parameters:
            solver (ConstraintSolverImpl): The inverse problem solver to be set.
    )";

    static auto addTCPTarget = R"(
        Add a TCP target to pilot from the Move, Program or IO windows.
        From the `constraint` parameter, the TCP and its target are automatically retrieved from the SoftRobotsBaseConstraint component's parameters.

        Example:
        ```python
        # Definition of the target to follow for the TCP. It is controllable from the GUI (_i.e._ Move, IO or Program windows).
        target = modelling.addChild('Target')
        target.addObject('EulerImplicitIntegrationScheme', firstOrder=True)
        target.addObject('CGLinearSolver', iterations=50, tolerance=1e-10, threshold=1e-10)
        target.addObject('MechanicalObject', template='Rigid3',
                            position=[0, -150, 0, 0, 0, 0, 1],
                            showObject=True, showObjectScale=20)
        [...]

        # Definition of the TCP effector.
        effector.addObject('PositionEffector', 
                            template='Rigid3', indices=[0],
                            effectorGoal=target.getMechanicalState().position.linkpath)

        # Add the TCP target to the GUI.
        Sofa.ImGui.addTCPTarget(label="TCP Target", 
                                constraint=effector.PositionEffector, 
                                min=-40, max=40)

        ```

        Parameters:
            label (str): The label for the TCP target.
            constraint (SoftRobotsBaseConstraint): The constraint associated with the TCP. For example, PositionEffector or BarycentricCenterEffector.
            min (object): Maximum distance allowed below the initial value on x, y and z axis.
            max (object): Maximum distance allowed above the initial value on x, y and z axis.
            group (str, optional): The group to which the TCP taraget belongs to. Default is an empty string.
            help (str, optional): Help text for the TCP target. Default is an empty string.
            minRotation (float, optional): The minimum rotation value for the TCP targer. Default is -2 * pi.
            maxRotation (float, optional): The maximum rotation value for the TCP target. Default is 2 * pi.
    )";

    static auto clearTCPTargets = R"(
        Clear all added TCPTargets.
    )";

    static auto addActuator = R"(
        Add an actuator to pilot from the Move, Program or IO windows.

        Parameters:
            label (str): The label for the actuator.
            constraint (SoftRobotsBaseConstraint): The constraint associated with the actuator.
            min (object): The minimum value for the actuator.
            max (object): The maximum value for the actuator.
            group (str, optional): The group to which the actuator belongs. Default is an empty string.
            help (str, optional): Help text for the actuator. Default is an empty string.
    )";

        static auto clearActuators = R"(
        Clear all added actuators.
    )";

    static auto addAccessoryFeature = R"(
        Add an accessory (e.g. gripper) feature (e.g. opening) to the Move, Program or IO windows.

        Parameters:
            accessoryLabel (str): The label for the accessory.
            featureLabel (str): The label for the feature.
            data (object): The data associated with the feature.
            min (object, optional): The minimum value for the feature. Default is None.
            max (object, optional): The maximum value for the feature. Default is None.
            type (str, optional): The type of the feature. Default is "double".
    )";

    static auto clearAccessoryFeatures = R"(
        Clear all added accessory features.
    )";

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
