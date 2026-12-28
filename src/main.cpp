/*******************************************************************************
*  Implementation of QR code generator
*
*  Filename   : main.cpp
*  Description:
*    This C++ program implements a simple QR code generator.
*
*    This file is the primary app entry point.
*
*    The GUI is designed using wxFormBuilder and generated as wxWidgets code.
*
*  Change log:
*    2026-12-28  KSM  Initial version
*
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/

#include <wx/wx.h>
#include <wx/image.h>
#include "QR_gen_frame.h"
#include "app_config.h"


class wxApp_QR_gen : public wxApp
{
public:
    virtual bool OnInit() {

        wxImage::AddHandler(new wxPNGHandler);
        wxInitAllImageHandlers();

        SetAppDisplayName(AppConfig::APPLICATION_TITLE);
        wxFrame_QR_gen* p_frame;
        p_frame = new wxFrame_QR_gen();
        p_frame->Show(true);

        return true;
    }
};


wxIMPLEMENT_APP(wxApp_QR_gen);


/*******************************************************************************
*  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
*  Licensed under the MIT License. See the LICENSE file in the project root
*  for full license information.
*******************************************************************************/