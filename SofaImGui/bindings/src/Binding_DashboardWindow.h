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

#include <SofaImGui/config.h>
#include <pybind11/pybind11.h>

#include <SofaImGui/ImGuiGUIEngine.h>

namespace sofaimgui::python3 {

void addData(std::shared_ptr<ImGuiGUIEngine> engine,
                const std::string& label,
                pybind11::object data,
                pybind11::object min, pybind11::object max,
                const std::string& group,
                const std::string& help,
                std::string type);
void moduleAddDashboardWindow(pybind11::module &m);

} /// namespace 

