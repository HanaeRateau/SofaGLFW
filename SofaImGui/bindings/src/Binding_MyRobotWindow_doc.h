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

namespace sofaimgui::python3::doc::myrobotwindow
{
    static auto MyRobotWindow = R"(
        MyRobotWindow is a Python module that provides bindings for the MyRobot Window within Sofa Robotics.
        It allows users to set up the MyRobot Window from their SOFA Python scene.

        Usage:
        ```python
            import Sofa.ImGui as MyGui

            # Add an information to the MyRobot window of the GUI.
            MyGui.MyRobotWindow.Information.addData(description, data, group, help)

            # Add a setting to the MyRobot window of the GUI.
            MyGui.MyRobotWindow.Settings.addData(description, data, min, max, group, help, type)
        ```
    )";

    static auto old_addInformation = R"(
        :::info[DEPRECATED]
        Use `Sofa.ImGui.MyRobotWindow.Information.addData` instead.
        :::

        Add an information to the MyRobot window of the GUI.

        Parameters:
            description (str): Description of the information that will be displayed on the GUI.
            data (object): The data to be displayed. It can be a list, a numpy array, or any other iterable object.
    )";

    static auto old_addInformationInGroup = R"(
        :::info[DEPRECATED]
        Use `MyRobotWindow.Information.addData` instead.
        :::

        Add an information to the MyRobot window under the specified group.

        Parameters:
            description (str): Description of the information that will be displayed.
            data (object): The data to be displayed.
            group (str): The group in which the information will be displayed.
    )";

    static auto old_addSetting = R"(
        :::info[DEPRECATED]
        Use `MyRobotWindow.Settings.addData` instead.
        :::

        Add a setting to the MyRobot window.

        Parameters:
            description (str): Description of the setting that will be displayed.
            data (object): The setting value.
            min (object): The minimum allowed value.
            max (object): The maximum allowed value.
    )";

    static auto old_addSettingInGroup = R"(
        :::info[DEPRECATED]
        Use `MyRobotWindow.Settings.addData` instead.
        :::

        Add a setting to the MyRobot window under the specified group.

        Parameters:
            description (str): Description of the setting that will be displayed.
            data (object): The setting value.
            min (object): The minimum allowed value.
            max (object): The maximum allowed value.
            group (str): The group in which the setting will be displayed.
    )";

    static auto old_listAvailablePortsCallback = R"(
        :::info[DEPRECATED]
        Use `MyRobotWindow.Connection.registerAvailablePortsCallback` instead.
        :::

        Register an object method that returns the available connection ports.
        The method is called when the available ports are updated.

        Parameters:
            instance (object): The object containing the callback method.
            callbackName (str): The name of the method that returns a list of port names.
    )";

    static auto old_getSelectedPort = R"(
        :::info[DEPRECATED]
        Use `MyRobotWindow.Connection.getSelectedPort` instead.
        :::

        Get the port currently selected in the MyRobot window.

        Returns:
            str: The selected port name.
    )";

    static auto old_updateAvailablePorts = R"(
        :::info[DEPRECATED]
        Use `MyRobotWindow.Connection.updateAvailablePorts` instead.
        :::

        Update the connection window with the ports returned by the registered callback.
    )";

    static auto registerAvailablePortsCallback = R"(
        Register an object method that returns the available connection ports.
        The method is called when updateAvailablePorts() is invoked.

        Parameters:
            instance (object): The object containing the callback method.
            callbackName (str): The name of the method that returns a list of port names.
    )";

    static auto getSelectedPort = R"(
        Get the port currently selected in the MyRobot window.

        Returns:
            str: The selected port name.
    )";

    static auto updateAvailablePorts = R"(
        Update the connection window with the ports returned by the registered callback.
    )";

    static auto information_addData = R"(
        Add information to the MyRobot window.

        Parameters:
            label (str): The label displayed for the information.
            data (object): The information value to display.
            group (str): The group in which the information is displayed. Default is an empty string.
            help (str): Help text associated with the information. Default is an empty string.
    )";

    static auto settings_addData = R"(
        Add a setting to the MyRobot window.

        Parameters:
            label (str): The label displayed for the setting.
            data (object): The setting value.
            min (object, optional): The minimum allowed value. Defaults to None.
            max (object, optional): The maximum allowed value. Defaults to None.
            group (str, optional): The group in which the setting is displayed. Default is "Default".
            help (str, optional): Help text associated with the setting. Defaults to an empty string.
            type (str, optional): The type of the setting, such as "double", "int", or "string". Defaults to "double".
    )";
}
