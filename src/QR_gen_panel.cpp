/*******************************************************************************
*  Implementation of QR code generator
*
*  Filename   : QR_gen_panel.cpp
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

#include "QR_gen_panel.h"
#include "app_config.h"
#include <wx/dcbuffer.h>
#include <wx/brush.h>
#include <wx/dcmemory.h>


/// @brief Constructor for panel that shows the graphical QR code
/// @param parent
/// @param winid
/// @param pos
/// @param size
/// @param style
wxPanel_code::wxPanel_code(wxWindow* parent,
    wxWindowID winid,
    const wxPoint& pos,
    const wxSize& size,
    long style)
    : wxPanel(parent, winid, pos, size, style),
      n_qr_square(0),
      p_qr_raw(nullptr),
      dc_buffer_bitmap(wxBitmap(1,1))
{

    Bind(wxEVT_PAINT, &wxPanel_code::on_paint, this);
    Bind(wxEVT_SIZE, &wxPanel_code::on_size, this);
    Bind(wxEVT_ERASE_BACKGROUND, &wxPanel_code::on_erase_background, this);
    SetDoubleBuffered(true);
}


/// @brief Destructor for the graphical QR code panel
wxPanel_code::~wxPanel_code()
{
    delete [] p_qr_raw;
}


/// @brief Called by the frame to sync panel QR graphic with generated QR
/// @param p_qr pointer to QrCode object
void wxPanel_code::update_QR_code(qrcodegen::QrCode const *p_qr)
{
    if (p_qr)
    {
        uint32_t n_border = AppConfig::N_BORDER_MODULES;
        delete [] p_qr_raw;
        int qr_size = p_qr->getSize();
        n_qr_square = qr_size + 2*n_border;
        p_qr_raw = new bool[n_qr_square*n_qr_square];
        bool *p_next = p_qr_raw;

        // copy the QR code representation into a raw boolean array
        for (int y=0; y<n_qr_square; ++y)
            for (int x=0; x<n_qr_square; ++x)
            {
                bool b = p_qr->getModule(x-n_border, y-n_border);
                *p_next++ = b;
            }

        render_QR_code_to_buffer();
        Refresh();
    }
}


/// @brief wxEVT_SIZE handler for the grid panel
/// @param event
void wxPanel_code::on_size(wxSizeEvent& event)
{
    wxSize size = GetClientSize();
    if (size.x>0 && size.y>0)
    {
        dc_buffer_bitmap = wxBitmap(size);
        render_QR_code_to_buffer();
        Refresh();
    }
    event.Skip();
}


/// @brief wxEVT_PAINT handler for the grid panel
/// @param event
void wxPanel_code::on_paint(wxPaintEvent& event)
{
    wxBufferedPaintDC(this, dc_buffer_bitmap);
    event.Skip();
}


/// @brief wxEVT_ERASE_BACKGROUND handler for the grid panel
/// @param event
void wxPanel_code::on_erase_background(wxEvent& event)
{
    event.Skip();
}


/// @brief Render QR code to DC bitmap (default) or provided bitmap
/// @param p_bmp optional pointer to bitmap target (default==nullptr==render to DC)
void wxPanel_code::render_QR_code_to_buffer(wxBitmap *p_bmp)
{
    if (n_qr_square > 0)
    {
        wxBitmap* dc_bitmap;

        // calculate size of module (block) and offset of QR code in panel
        wxSize panel_size = GetClientSize();
        int x_size = panel_size.GetWidth();
        int y_size = panel_size.GetHeight();
        int small_size = x_size <= y_size ? x_size : y_size;
        int block_size = small_size / n_qr_square;

        if (p_bmp)
        {
            // render to the given bitmap, setting the size for our QR code
            // at the current panel size
            dc_bitmap = p_bmp;
            int bmp_square_size = block_size * n_qr_square;
            x_size = bmp_square_size;
            y_size = bmp_square_size;
            *p_bmp = wxBitmap(x_size, y_size, 24);
        }
        else
        {   // just render to the device context
            dc_bitmap = &dc_buffer_bitmap;
        }

        // start with a blank canvas
        wxMemoryDC dc(*dc_bitmap);
        dc.SetBackground(wxBrush(wxColour(AppConfig::BACKGROUND_COLOR)));
        dc.Clear();

        // configure the pen (brush will configure on-the-fly)
        dc.SetPen(*wxTRANSPARENT_PEN);
        wxBrush brush_0 = wxBrush(wxColour(AppConfig::BIT_0_COLOR));
        wxBrush brush_1 = wxBrush(wxColour(AppConfig::BIT_1_COLOR));
        bool b_last_bit = false;
        dc.SetBrush(brush_0);

        // calculate the offset (these should result in 0 when rendered to p_bmp)
        int x_offset = (x_size - n_qr_square*block_size) / 2;
        int y_offset = (y_size - n_qr_square*block_size) / 2;

        // draw the grid
        bool *p_qr = p_qr_raw;
        for (int i=0; i<n_qr_square; ++i)
        {
            int y = y_offset + i*block_size;
            int x = x_offset;
            for (int j=0; j<n_qr_square; ++j)
            {
                bool b = *p_qr++;

                if (b != b_last_bit)
                {
                    if (b)
                        dc.SetBrush(brush_1);
                    else
                        dc.SetBrush(brush_0);
                    b_last_bit = b;
                }
                dc.DrawRectangle(x, y, block_size, block_size);
                x += block_size;
            }
        }
    }
}


/// @brief Interface function for frame to get the rendered bitmap
/// @param p_bmp pointer to the target bitmap for rendering
/// @return true if successfully rendered; false otherwise
bool wxPanel_code::get_QR_code_bitmap(wxBitmap *p_bmp)
{
    if (p_bmp)
    {
        render_QR_code_to_buffer(p_bmp);
        return p_bmp->IsOk();
    }

    return false;
}


/*******************************************************************************
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/