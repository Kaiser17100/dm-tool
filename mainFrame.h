#pragma once
#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/notebook.h>
#include "players.h"
#include "musicFile.h"

class mainFrame : public wxFrame
{
	public:
		std::vector<player> playerArr;
		std::vector<musicF> musicArr;
		mainFrame(const wxString &title);

	private:
		void readData();
		bool saveAction();

		void createPlayersTab(wxListView* list);
		void onChangeWithoutSave(wxBookCtrlEvent& event);
		void onPlayersSaveButtonClicked(wxCommandEvent& event);
		void onTextWriten(wxCommandEvent& event);
		void onPlayerSelected(wxListEvent& event);
		
		void onMusicCategorySelected(wxCommandEvent& event);
		void onMusicSearch(wxCommandEvent& event);
		void onMusicSelected(wxListEvent& event);
		void playMusic(wxString name);
		void randomMusic(wxCommandEvent& event);

		void onMusicButtonClicked(wxCommandEvent& event);

		void onSpellsButtonClicked(wxCommandEvent& event);
		void onClassesButtonClicked(wxCommandEvent& event);

};

