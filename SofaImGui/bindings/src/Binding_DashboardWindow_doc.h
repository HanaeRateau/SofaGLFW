/******************************************************************************
 *                 SOFA, SimulatDashboardn Open-Framework Architecture                *
 *                    (c) 2021 INRIA, USTL, UJF, CNRS, MGH                     *
 *                                                                             *
 * This program is free software; you can redistribute it and/or modify it     *
 * under the terms of the GNU Lesser General Public License as published by    *
 * the Free Software FoundatDashboardn; either versDashboardn 2.1 of the License, or (at     *
 * your optDashboardn) any later versDashboardn.                                             *
 *                                                                             *
 * This program is distributed in the hope that it will be useful, but WITHOUT *
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or       *
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License *
 * for more details.                                                           *
 *                                                                             *
 * You should have received a copy of the GNU Lesser General Public License    *
 * along with this program. If not, see <http://www.gnu.org/licenses/>.        *
 *******************************************************************************
 * Contact informatDashboardn: contact@sofa-framework.org                             *
 ******************************************************************************/

#pragma once

namespace sofaimgui::python3::doc::dashboardwindow
{
    static auto DashboardWindow = R"(
        The DashboardWindow is a window in the GUI that allows users to add data for display and monitoring. 
        It provides methods to add data, clear data, and manage the display of data in the window.

        Usage:
        ```python
            import Sofa.ImGui as MyGui
            
            # Add data to the DashboardWindow.
            MyGui.DashboardWindow.addData(label, data, min, max, group, help, type)
        ```
    )";

    static auto addData = R"(
        Add data to the DashboardWindow. 

        Parameters:
            label (str): The label for the data.
            data (object): The data to be added. It can be of various types such as int, float, list, etc.
            min (object, optional): The minimum value for the data. Default is None.
            max (object, optional): The maximum value for the data. Default is None.
            group (str, optional): The group to which the data belongs. Default is an empty string.
            help (str, optional): Help text for the data. Default is an empty string.
            type (str, optional): The type of the data. Default is "double".
    )";
}


