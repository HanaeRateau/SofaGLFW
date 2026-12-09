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

namespace sofaimgui::python3::doc::movewindow
{
        static auto MoveWindow = R"(
        :::info[DEPRECATED]
        MoveWindow is deprecated and will be removed in future versions. 
        Use `Sofa.ImGui.addTCP`, `Sofa.ImGui.addActuator`, and `Sofa.ImGui.addAccessoryFeature` instead.
        :::

        MoveWindow is a submodule of the Sofa.ImGui module that provides bindings for the Move window within the SOFA framework.
        It allows users to set up the Move window from their SOFA Python scene.
        
        Usage:
        ```python
            import Sofa.ImGui as MyGui
            
            # Set the description displayed on the GUI for the TCP and actuators.
            MyGui.MoveWindow.setTCPDescription(positionDescription, rotationDescription)
            MyGui.MoveWindow.setActuatorsDescription(description)

            # Set the sliders limits for the TCP and actuators.
            MyGui.MoveWindow.setTCPLimits(minPosition, maxPosition, minOrientation, maxOrientation)
            MyGui.MoveWindow.setActuatorsLimits(min, max)

            # Set the actuators to be displayed on the GUI.
            MyGui.MoveWindow.setActuators(actuatorsData, indicesInProblem, valueType)

            # Add an accessory (e.g. gripper) to the Move window.
            MyGui.MoveWindow.addAccessory(description, data, min, max)
        ```
        )";

        static auto setTCPDescription = R"(
            :::info[DEPRECATED] 
            Use `Sofa.ImGui.addTCP` instead.
            :::
            
            Set the description displayed on the GUI(positionDescription, rotationDescription). 
            Use this to display the right unit.
            Parameters:
                positionDescription (str): Description of the TCP position that will be displayed on the GUI.
        )";

        static auto setTCPLimits = R"(
            :::info[DEPRECATED] 
            Use `Sofa.ImGui.addTCP` instead.
            :::
            
            Set the sliders limits for the TCP.

            Parameters:
                minPosition (float): Maximum distance allowed below the initial value on x, y and z axis.
                maxPosition (float): Maximum distance allowed above the initial value on x, y and z axis.
                minOrientation (float): Minimum value for the TCP sliders.
                maxOrientation (float): Maximum value for the TCP sliders.
        )";

        static auto setActuatorsDescription = R"(
            :::info[DEPRECATED] 
            Use `Sofa.ImGui.addActuator` instead.
            :::
            
            Set the description displayed on the GUI. 
            Use this to display the right info and unit.

            Parameters:
                description (str): Description of the actuator that will be displayed on the GUI.
        )";

        static auto setActuatorsLimits = R"(
            :::info[DEPRECATED] 
            Use `Sofa.ImGui.addActuator` instead.
            :::
            
            Set the sliders limits for the actuator number 'id'.

            Parameters:
                min (float): Minimum value for the actuator sliders.
                max (float): Maximum value for the actuator sliders.
        )";

        static auto setActuatorLimits = R"(
            :::info[DEPRECATED] 
            Use `Sofa.ImGui.addActuator` instead.
            :::
            
            Set the sliders limits for the actuator number 'id'.

            Parameters:
                id (int): The index of the actuator to set the limits for.
                min (float): Minimum value for the actuator sliders.
                max (float): Maximum value for the actuator sliders.
        )";

        static auto setActuators = R"(
            :::info[DEPRECATED] 
            Use `Sofa.ImGui.addActuator` instead.
            :::
            
            Set the actuators to be displayed on the GUI.

            Parameters:
                actuatorsData (list of BaseData): The list of actuators data to be displayed on the GUI.
                indicesInProblem (list of int): The list of indices of the actuators in the problem.
                valueType (str): The type of the actuator values (e.g., "double", "float", etc.).
        )";

        static auto addAccessory = R"(
            :::info[DEPRECATED] 
            Use `Sofa.ImGui.addAccessoryFeature` instead.
            :::
            
            Add an accessory (e.g. gripper) to the Move, Program or IO windows.

            Parameters:
                description (str): The label of the feature.
                data (BaseData): The data associated with the feature.
                min (float): The minimum value for the feature.
                max (float): The maximum value for the feature.
        )";
}
