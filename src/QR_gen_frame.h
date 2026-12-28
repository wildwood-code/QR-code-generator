/*******************************************************************************
*  Implementation of QR code generator
*
*  Filename   : QR_gen_frame.h
*  Description:
*    This C++ program implements a simple QR code generator.
*
*    This file defines the interface for the main form/window of the GUI.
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

#include "QR_generator_ui.h"
#include "qrcodegen.hpp"
#include <optional>

class wxFrame_QR_gen : public wxFrame_QR_gen_main
{
protected:
    // stored location for the generated QR code
    std::optional<qrcodegen::QrCode> qr_code;

public:
    // construction and destruction
    wxFrame_QR_gen();
    virtual ~wxFrame_QR_gen() = default;

protected:
    // event handlers
    void on_size(wxSizeEvent& event);
    void on_text_change(wxCommandEvent& event);
    void on_text_kill_focus(wxFocusEvent& event);
    void on_click_copy(wxCommandEvent& event);
    void on_click_save_svg(wxCommandEvent& event);
    void on_click_save_png(wxCommandEvent& event);
    void on_click_close(wxCommandEvent& event);
    void on_set_focus(wxFocusEvent& event);

    // utility functions
    wxString to_SVG_string();
};


/*******************************************************************************
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/