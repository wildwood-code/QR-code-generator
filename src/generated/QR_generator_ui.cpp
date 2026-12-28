///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "../QR_gen_panel.h"

#include "QR_generator_ui.h"

///////////////////////////////////////////////////////////////////////////

wxFrame_QR_gen_main::wxFrame_QR_gen_main( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer_outer;
	bSizer_outer = new wxBoxSizer( wxVERTICAL );

	m_panel_outer = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizer_inner;
	bSizer_inner = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer_entry;
	bSizer_entry = new wxBoxSizer( wxHORIZONTAL );

	m_staticText_entry_label = new wxStaticText( m_panel_outer, wxID_ANY, wxT("Text/URL:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText_entry_label->Wrap( -1 );
	bSizer_entry->Add( m_staticText_entry_label, 0, wxALIGN_CENTER|wxALL, 5 );

	m_textCtrl_entry = new wxTextCtrl( m_panel_outer, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer_entry->Add( m_textCtrl_entry, 1, wxALIGN_CENTER|wxALIGN_LEFT|wxALL, 5 );


	bSizer_inner->Add( bSizer_entry, 0, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizer_main;
	bSizer_main = new wxBoxSizer( wxHORIZONTAL );

	m_panel_QR = new wxPanel_code( m_panel_outer, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer_main->Add( m_panel_QR, 1, wxEXPAND | wxALL, 5 );

	wxBoxSizer* bSizer_buttons;
	bSizer_buttons = new wxBoxSizer( wxVERTICAL );


	bSizer_buttons->Add( 0, 0, 1, wxEXPAND, 5 );

	m_button_copy = new wxButton( m_panel_outer, wxID_ANY, wxT("Copy to\nbitmap"), wxDefaultPosition, wxSize( 96,40 ), 0 );
	bSizer_buttons->Add( m_button_copy, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );


	bSizer_buttons->Add( 0, 12, 0, wxEXPAND, 5 );

	m_button_save_SVG = new wxButton( m_panel_outer, wxID_ANY, wxT("Save as\nSVG"), wxDefaultPosition, wxSize( 96,40 ), 0 );
	bSizer_buttons->Add( m_button_save_SVG, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );


	bSizer_buttons->Add( 0, 12, 0, wxEXPAND, 5 );

	m_button_save_PNG = new wxButton( m_panel_outer, wxID_ANY, wxT("Save as\nPNG"), wxDefaultPosition, wxSize( 96,40 ), 0 );
	bSizer_buttons->Add( m_button_save_PNG, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );


	bSizer_buttons->Add( 0, 12, 0, wxEXPAND, 5 );

	m_button_close = new wxButton( m_panel_outer, wxID_ANY, wxT("Close"), wxDefaultPosition, wxSize( 96,40 ), 0 );
	bSizer_buttons->Add( m_button_close, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );


	bSizer_buttons->Add( 0, 0, 1, wxEXPAND, 5 );


	bSizer_main->Add( bSizer_buttons, 0, wxBOTTOM|wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 12 );


	bSizer_inner->Add( bSizer_main, 1, wxEXPAND, 5 );


	m_panel_outer->SetSizer( bSizer_inner );
	m_panel_outer->Layout();
	bSizer_inner->Fit( m_panel_outer );
	bSizer_outer->Add( m_panel_outer, 1, wxEXPAND | wxALL, 0 );


	this->SetSizer( bSizer_outer );
	this->Layout();

	this->Centre( wxBOTH );
}

wxFrame_QR_gen_main::~wxFrame_QR_gen_main()
{
}
