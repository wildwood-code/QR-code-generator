/*******************************************************************************
*  Implementation of QR code generator
*
*  Filename   : QR_gen_panel.h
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

#include <wx/panel.h>
#include <wx/bitmap.h>
#include "qrcodegen.hpp"


class wxPanel_code : public wxPanel
{
protected:
    wxBitmap dc_buffer_bitmap;  // DC device context bitmap buffer
    uint32_t n_qr_square;       // dimensions of QR code n_qr_square x n_qr_square
    bool *p_qr_raw;             // raw boolean array of QR code

public:
    // construction and destruction
    wxPanel_code(wxWindow* parent,
        wxWindowID winid = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxTAB_TRAVERSAL|wxNO_BORDER);
    virtual ~wxPanel_code();

    // keep panel from stealing focus
    bool AcceptsFocus() const override { return false; }
    bool AcceptsFocusFromKeyboard() const override { return false; }

    // interface between frame and panel
    void update_QR_code(qrcodegen::QrCode const *p_qr);

    // QR code output functions
    bool get_QR_code_bitmap(wxBitmap *p_bmp);

protected:
    // event handlers
    void on_paint(wxPaintEvent& event);
    void on_size(wxSizeEvent& event);
    void on_erase_background(wxEvent& event);

    // support functions
    void render_QR_code_to_buffer(wxBitmap *p_bmp=nullptr);
};


/*******************************************************************************
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/