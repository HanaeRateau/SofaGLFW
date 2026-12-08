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

namespace sofaimgui::python3::doc::plottingwindow
{
    static auto PlottingWindow = R"(
        PlottingWindow is a Python module that provides bindings for the Plotting Window within Sofa Robotics.
        It allows users to set up the Plotting Window from their SOFA Python scene.

        Usage:
        ```python
            import Sofa.ImGui

            # Add a data to the Plotting window of the GUI. It will be displayed in a subplot.
            Sofa.ImGui.PlottingWindow.addData("MydataLabel", data)

            # Add a data in the subplot with index 1 of the Plotting window of the GUI.
            Sofa.ImGui.PlottingWindow.addData("MydataLabel", data, subplotIndex=1)
        ```
    )";

    static auto addData = R"(
        Add data to the Plotting window of the GUI

        Parameters:
            label (str): The label for the data.
            data (object): The data to be plotted. It can be a list, a numpy array, or any other iterable object.
            type (str, optional): The type of the data. It can be "double", "int", or "string". Default is "double".
            subplotIndex (int, optional): The index of the subplot where the data will be plotted. Default is 0.
    )";
}
