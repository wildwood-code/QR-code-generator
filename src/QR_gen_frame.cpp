/*******************************************************************************
*  Implementation of QR code generator
*
*  Filename   : QR_gen_frame.cpp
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

#include "QR_gen_frame.h"
#include "QR_gen_panel.h"
#include "app_config.h"
#include <wx/clipbrd.h>
#include <wx/log.h>
#include <wx/file.h>
#include <wx/filedlg.h>


/// @brief wxFrame_QR_gen constructor
wxFrame_QR_gen::wxFrame_QR_gen()
: wxFrame_QR_gen_main(nullptr)
{
    SetTitle(AppConfig::APPLICATION_TITLE);

    // set the application icons
    SetIcons(wxIconBundle("#1", nullptr));

    // get id's for controls
    int id_button_copy = m_button_copy->GetId();
    int id_button_save_svg  = m_button_save_SVG->GetId();
    int id_button_save_png  = m_button_save_PNG->GetId();
    int id_button_close = m_button_close->GetId();

    // bind events
    Bind(wxEVT_SIZE, &wxFrame_QR_gen::on_size, this);
    Bind(wxEVT_BUTTON, &wxFrame_QR_gen::on_click_copy, this, id_button_copy);
    Bind(wxEVT_BUTTON, &wxFrame_QR_gen::on_click_save_svg, this, id_button_save_svg);
    Bind(wxEVT_BUTTON, &wxFrame_QR_gen::on_click_save_png, this, id_button_save_png);
    Bind(wxEVT_BUTTON, &wxFrame_QR_gen::on_click_close, this, id_button_close);
    m_textCtrl_entry->Bind(wxEVT_TEXT,  &wxFrame_QR_gen::on_text_change, this);
    m_textCtrl_entry->Bind(wxEVT_KILL_FOCUS, &wxFrame_QR_gen::on_text_kill_focus, this);
    m_textCtrl_entry->Bind(wxEVT_SET_FOCUS, &wxFrame_QR_gen::on_set_focus, this);

    // set some example text and generate the code...
    m_textCtrl_entry->SetValue(AppConfig::DEFAULT_TEXT_URL);
    m_textCtrl_entry->SetInsertionPoint(0);
    m_textCtrl_entry->SelectNone();
}


/// @brief Handler for Text/URL control event wxEVT_TEXT
/// @param event
void wxFrame_QR_gen::on_text_change(wxCommandEvent& event)
{
    wxString text_raw = event.GetString();
    wxString text = text_raw.Strip(wxString::both);

    qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(text, qrcodegen::QrCode::Ecc::LOW);
    qr_code = qr;

    // update and redraw the QR code
    m_panel_QR->update_QR_code(&qr);
}


/// @brief Handler for Text/URL control event wxEVT_KILL_FOCUS
/// @param event
void wxFrame_QR_gen::on_text_kill_focus(wxFocusEvent& event)
{
    wxString text_raw = m_textCtrl_entry->GetValue();
    wxString text = text_raw.Strip(wxString::both);

    if (text.length() != text_raw.length())
    {
        m_textCtrl_entry->ChangeValue(text);
        wxLogDebug("Stripped spaces from text input");
    }

    event.Skip();
}


/// @brief Handler for frame event wxEVT_SIZE
/// @param event
void wxFrame_QR_gen::on_size(wxSizeEvent& event)
{
    wxLogDebug("on_size event");
    event.Skip();
}


/// @brief Handler for text input event wxEVT_SET_FOCUS
/// @param event
void wxFrame_QR_gen::on_set_focus(wxFocusEvent& event)
{
    event.Skip();
    m_textCtrl_entry->Unbind(wxEVT_SET_FOCUS, &wxFrame_QR_gen::on_set_focus, this);

    CallAfter([this]()
    {
        m_textCtrl_entry->SetInsertionPoint(0);
        m_textCtrl_entry->SelectNone();
    });
}


/// @brief Handler for "Copy" button event wxEVT_BUTTON
/// @param event
void wxFrame_QR_gen::on_click_copy(wxCommandEvent& event)
{
    wxBitmap bmp;

    if (m_panel_QR->get_QR_code_bitmap(&bmp))
    {
        if (wxTheClipboard->Open())
        {
            wxTheClipboard->SetData(new wxBitmapDataObject(bmp));
            wxTheClipboard->Close();
        }
    }
}


/// @brief Handler for "Save SVG" button event wxEVT_BUTTON
/// @param event
void wxFrame_QR_gen::on_click_save_svg(wxCommandEvent& event)
{
    wxFileDialog dlg(this,
        "Save file...",
        wxFileName::GetCwd(),
        wxEmptyString,
        "SVG files (*.svg)|*.svg",
        wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    if (dlg.ShowModal()!=wxID_OK)
        return;

    wxString filename = dlg.GetPath();

    if (filename.IsEmpty())
        return;

    wxString svg = to_SVG_string();

    if (svg.IsEmpty())
        return;

    wxFile file(filename, wxFile::write);
    if (file.IsOpened())
    {
        // Defaults to UTF-8 encoding (wxConvUTF8)
        if (!file.Write(svg))
            wxLogError("Failed to write SVG data to '%s'.", filename);

        file.Close();
    }
    else
    {
        wxLogError("Could not open '%s' for writing.", filename);
    }
}


/// @brief Handler for "Save PNG" button event wxEVT_BUTTON
/// @param event
void wxFrame_QR_gen::on_click_save_png(wxCommandEvent& event)
{
    wxFileDialog dlg(this,
        "Save file...",
        wxFileName::GetCwd(),
        wxEmptyString,
        "PNG files (*.png)|*.png",
        wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    if (dlg.ShowModal()!=wxID_OK)
        return;

    wxString filename = dlg.GetPath();

    if (filename.IsEmpty())
        return;

    wxBitmap bmp;

    if (m_panel_QR->get_QR_code_bitmap(&bmp))
    {
        if (!bmp.SaveFile(filename, wxBITMAP_TYPE_PNG))
            wxLogError("Failed to write PNG data to '%s'.", filename);
    }
}


/// @brief Handler for "Close" button event wxEVT_BUTTON
/// @param event
void wxFrame_QR_gen::on_click_close(wxCommandEvent& event)
{
    Close();
}


/// @brief Convert the current QR code to an SVG string
/// @return SVG string if valid QR code; "" otherwise
wxString wxFrame_QR_gen::to_SVG_string()
{
    if (qr_code.has_value())
    {
        qrcodegen::QrCode qr = *qr_code;

        int border = AppConfig::N_BORDER_MODULES;
        int size = qr.getSize();
        int total = size + border * 2;

        wxString svg;
        svg.Alloc(static_cast<size_t>(size) * size * 16 + 256);

        svg << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            << "<svg xmlns=\"http://w3.org\" version=\"1.1\" "
            << "viewBox=\"0 0 " << total << " " << total << "\" stroke=\"none\">\n"
            << "\t<rect width=\"100%\" height=\"100%\" fill=\"#FFFFFF\"/>\n"
            << "\t<path d=\"";

        bool first = true;
        for (int y = 0; y < size; y++)
        {
            for (int x = 0; x < size; x++)
            {
                if (qr.getModule(x, y))
                {
                    if (!first)
                    {
                        svg << " ";
                    }
                    first = false;
                    svg << "M" << (x + border) << "," << (y + border) << "h1v1h-1z";
                }
            }
        }

        svg << "\" fill=\"#000000\"/>\n"
            << "</svg>\n";

        return svg;
    }
    else
    {
        return "";
    }
}


/*******************************************************************************
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/