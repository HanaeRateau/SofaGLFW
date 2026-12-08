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

namespace sofaimgui::python3::doc::iowindow
{
    static auto IOWindow = R"(
        The IOWindow submodule of the Sofa.ImGui module provides functions to add data to the IOWindow of the GUI.
        It allows users to add data that can be subscribed to or published from the IOWindow. 

        Usage:
        ```python
            import Sofa.ImGui as MyGui
            
            # Add a data to subscribe to in the IO window.
            MyGui.IOWindow.Input.addData(label1, data1)

            # Add a data to publish from the IO window.
            MyGui.IOWindow.Output.addData(label2, data2)

            # Add a data to subscribe to and publish from the IO window.
            MyGui.IOWindow.addData(label3, data3)
        ```
    )";

    static auto addSubscribableData = R"(
        :::info[DEPRECATED]
        Use `Sofa.ImGui.IOWindow.Input.addData` instead.
        :::
        
        Add a data to subscribe to in the IO window.

        Parameters:
            label (str): The label for the data.
            data (object): The data to be subscribed to.
            min (object, optional): The minimum value for the data. Default is None.
            max (object, optional): The maximum value for the data. Default is None.
            group (str, optional): The group to which the data belongs. Default is an empty string.
            help (str, optional): Help text for the data. Default is an empty string.
            type (str, optional): The type of the data. Default is "double".
    )";

    static auto outputAddData = R"(
        Add a data to publish from the IO window.

        Parameters:
            label (str): The label for the data.
            data (object): The data to be published.
            min (object, optional): The minimum value for the data. Default is None.
            max (object, optional): The maximum value for the data. Default is None.
            group (str, optional): The group to which the data belongs. Default is an empty string.
            help (str, optional): Help text for the data. Default is an empty string.
            type (str, optional): The type of the data. Default is "double".
    )";

    static auto inputAddData = R"(
        Add a data to subscribe to in the IO window.

        Parameters:
            label (str): The label for the data.
            data (object): The data to be subscribed to.
            min (object, optional): The minimum value for the data. Default is None.
            max (object, optional): The maximum value for the data. Default is None.
            group (str, optional): The group to which the data belongs. Default is an empty string.
            help (str, optional): Help text for the data. Default is an empty string.
            type (str, optional): The type of the data. Default is "double".
    )";

    static auto addData = R"(
        Add a data to subscribe to and publish from the IO window.

        Parameters:
            label (str): The label for the data.
            data (object): The data to be subscribed to and published from.
            min (object, optional): The minimum value for the data. Default is None.
            max (object, optional): The maximum value for the data. Default is None.
            group (str, optional): The group to which the data belongs. Default is an empty string.
            help (str, optional): Help text for the data. Default is an empty string.
            type (str, optional): The type of the data. Default is "double".
    )";
}


