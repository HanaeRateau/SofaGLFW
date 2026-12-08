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

namespace sofaimgui::python3::doc::programwindow
{
    static auto ProgramWindow = R"(
            ProgramWindow is a Python module that provides bindings for the Program Window within Sofa Robotics.
            It allows users to set up the Program Window from their SOFA Python scene.

            Usage:
            ```python
            import Sofa.ImGui
            Sofa.ImGui.ProgramWindow.addGripper(gripperData, minClosingDistance, maxOpeningDistance)
            Sofa.ImGui.ProgramWindow.setProgramFilename(filename)
            ```
    )";

    static auto addGripper = R"(
        Add the pick action to the program window.

        Parameters:
            data (BaseData): The data representing the gripper's distance.
            minClosingDistance (float): The minimum closing distance of the gripper.
            maxOpeningDistance (float): The maximum opening distance of the gripper.
    )";

    static auto setProgramFilename = R"(
        Set the program filename to import.

        Parameters:
            filename (str): The filename of the program to import.
    )";
    
    static auto importProgram = R"(
        :::info[DEPRECATED]
        Use `ProgramWindow.setProgramFilename` instead.
        :::

        Import a program from the specified filename.

        Parameters:
            filename (str): The filename of the program to import.
    )";
}
