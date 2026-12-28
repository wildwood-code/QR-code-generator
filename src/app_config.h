/*******************************************************************************
*  Implementation of QR code generator
*
*  Filename   : app_config.h
*  Description:
*    This C++ program implements a simple QR code generator.
*
*  Change log:
*    2026-12-28  KSM  Initial version
*
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/

#pragma once

#include <cstdint>


namespace AppConfig
{
    inline constexpr const char* APPLICATION_TITLE = "QR Code Generator";

    // default text/URL
    inline constexpr const char* DEFAULT_TEXT_URL = "https://github.com/wildwood-code/QR-code-generator";

    // QR definitions
    inline constexpr int N_BORDER_MODULES = 4;  // blank square rows/cols on all 4 borders

    // color definitions
    inline constexpr uint32_t BACKGROUND_COLOR = 0xF0'F0'F0;
    inline constexpr uint32_t BIT_1_COLOR      = 0x00'00'00;
    inline constexpr uint32_t BIT_0_COLOR      = 0xFF'FF'FF;
}


/*******************************************************************************
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/