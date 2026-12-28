///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
class wxPanel_code;

#include <wx/string.h>
#include <wx/stattext.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/textctrl.h>
#include <wx/sizer.h>
#include <wx/panel.h>
#include <wx/button.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/frame.h>

///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
/// Class wxFrame_QR_gen_main
///////////////////////////////////////////////////////////////////////////////
class wxFrame_QR_gen_main : public wxFrame
{
	private:

	protected:
		wxPanel* m_panel_outer;
		wxStaticText* m_staticText_entry_label;
		wxTextCtrl* m_textCtrl_entry;
		wxPanel_code* m_panel_QR;
		wxButton* m_button_copy;
		wxButton* m_button_save_SVG;
		wxButton* m_button_save_PNG;
		wxButton* m_button_close;

	public:

		wxFrame_QR_gen_main( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("QR Generator"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 628,430 ), long style = wxCAPTION|wxCLOSE_BOX|wxMINIMIZE|wxMINIMIZE_BOX|wxRESIZE_BORDER|wxSYSTEM_MENU|wxTAB_TRAVERSAL );

		~wxFrame_QR_gen_main();

};

