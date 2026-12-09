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

namespace sofaimgui::python3::doc::simulationstate
{
    static auto SimulationState = R"(
        :::info[DEPRECATED]
        SimulationState is deprecated and will be removed in future versions.
        Use `Sofa.ImGui.DashboardWindow` instead.
        :::

        The SimulationState submodule of the Sofa.ImGui module provides functions to add data to the SimulationState pane of the GUI.
        It allows users to add data that can be subscribed to or published from the SimulationState pane. 

        Usage:
        ```python
            import Sofa.ImGui as MyGui
            
            # Add a data to subscribe to in the SimulationState pane.
            MyGui.SimulationState.addData(group, description, data)
        ```
    )";

    static auto addData =
        R"(
            :::info[DEPRECATED]
            Use `Sofa.ImGui.DashboardWindow.addData` instead.
            :::

            Add data to the SimulationState pane of the GUI.

            Parameters:
                group (str): The group to which the data belongs.
                description (str): A description of the data.
                data (object): The data to be added. It can be of various types such as int, float, list, etc.
        )";
}


