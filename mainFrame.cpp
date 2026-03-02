#include "mainFrame.h"
#include "players.h"
#include "musicFile.h"

#include <wx/wx.h>
#include <wx/dataview.h>
#include <wx/popupwin.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <shlobj_core.h>
#include <vector>
#include <codecvt>
#include <windows.h>
#include <shellapi.h>


enum IDs
{
	BUTTON_ID = 2,
	LIST_BOX_ID = 3,
	TEXT_BOX_ID = 4,
    LIST_CTRL_ID = 5,
    CHOICE_ID = 6
};

bool change = false;
wxTextCtrl* notesBox;
wxString selectedPlayer;
wxTextCtrl* searchBox;
wxListView* musicBox;


std::string findPath(std::string item)
{
    std::string pathDesktop;
    TCHAR appData[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPath(NULL,
        CSIDL_DESKTOPDIRECTORY | CSIDL_FLAG_CREATE,
        NULL,
        SHGFP_TYPE_CURRENT,
        appData)))
    {
        int Size = 0;
        while (appData[Size] != '\0') pathDesktop += appData[Size++];
        pathDesktop += item;
    }
    return pathDesktop;
}

void mainFrame::readData()
{

    // read player stats and info
    std::fstream playerFile(findPath("\\players.csv"), std::ios::in);
    if (!playerFile.good())
        wxLogDebug("Player File Not Found");
    std::string line = "";
    getline(playerFile, line);
    line = "";
    while (getline(playerFile, line))
    {
        std::string tempStr;
        player tempPlayer(tempStr);

        std::stringstream inputString(line);

        getline(inputString, tempStr, ',');
        tempPlayer.playerName = tempStr;
        getline(inputString, tempStr, ',');
        tempPlayer.charName = tempStr;
        getline(inputString, tempStr, ',');
        tempPlayer.level = tempStr;
        getline(inputString, tempStr, ',');
        tempPlayer.str = atoi(tempStr.c_str());
        getline(inputString, tempStr, ',');
        tempPlayer.dex = atoi(tempStr.c_str());
        getline(inputString, tempStr, ',');
        tempPlayer._const = atoi(tempStr.c_str());
        getline(inputString, tempStr, ',');
        tempPlayer._int = atoi(tempStr.c_str());
        getline(inputString, tempStr, ',');
        tempPlayer.wis = atoi(tempStr.c_str());
        getline(inputString, tempStr, ',');
        tempPlayer.cha = atoi(tempStr.c_str());
        getline(inputString, tempStr, ',');
        tempPlayer.notes = tempStr;

        this->playerArr.push_back(tempPlayer);
        line = "";
    }

    playerFile.close();

    // read music
    std::fstream musicFile(findPath("\\musics.csv"), std::ios::in);
    if (!musicFile.good())
        wxLogDebug("Player File Not Found");
    line = "";
    getline(musicFile, line);
    line = "";
    while (getline(musicFile, line))
    {
        std::string tempStr = "";
        musicF tempMusic(tempStr);

        std::stringstream inputString(line);

        getline(inputString, tempStr, ',');
        tempMusic.mood = tempStr;
        getline(inputString, tempStr, ',');
        tempMusic.name = tempStr;
        getline(inputString, tempStr, ',');
        tempMusic.url = tempStr;
        getline(inputString, tempStr, ',');
        tempMusic._notes = tempStr;

        this->musicArr.push_back(tempMusic);
        line = "";
    }

    musicFile.close();
}

bool mainFrame::saveAction()
{
    if (notesBox->IsModified())
    {
        int MAX = notesBox->GetNumberOfLines();
        wxString newNote = "";
        for (int i = 0; i < MAX; i++)
        {
            newNote.append(notesBox->GetLineText(i));
            if (i != MAX - 1)
                newNote.append("\n ");
        }
        std::fstream file;
        file.open(findPath("\\players.csv"), std::ios::out);
        if (!file.is_open())
            wxLogStatus("File not found");

        file << "Player,Name,Level,Str,Dex,Const,Int,Wis,Cha,Notes" << "\n";
        for (int i = 0; i < playerArr.size(); i++)
        {
            if (playerArr[i].playerName == selectedPlayer)
                playerArr[i].notes = newNote;
            file << playerArr[i].playerName << ",";
            file << playerArr[i].charName << ",";
            file << playerArr[i].level << ",";
            file << playerArr[i].str << ",";
            file << playerArr[i].dex << ",";
            file << playerArr[i]._const << ",";
            file << playerArr[i]._int << ",";
            file << playerArr[i].wis << ",";
            file << playerArr[i].cha << ",";
            file << playerArr[i].notes;
            file << "\n";
        }

        wxLogStatus("Saved");
        return true;
    }
    return false;
}

void mainFrame::createPlayersTab(wxListView *list)
{
    // categories of players' stats
    list->AppendColumn("Player Name");
    list->AppendColumn("Character Name");
    list->SetColumnWidth(1, 120);
    list->AppendColumn("Class(Level)");
    list->AppendColumn("Strength");
    list->AppendColumn("Dexterity");
    list->AppendColumn("Constitution");
    list->AppendColumn("Intelligence");
    list->AppendColumn("Wisdom");
    list->AppendColumn("Charisma");

    // adding players to list
    for (int i = 0; i < playerArr.size(); i++)
    {
        list->InsertItem(i, playerArr[i].playerName);
        list->SetItem(i, 1, playerArr[i].charName);
        list->SetItem(i, 2, playerArr[i].level);
        list->SetItem(i, 3, std::to_string(playerArr[i].str));
        list->SetItem(i, 4, std::to_string(playerArr[i].dex));
        list->SetItem(i, 5, std::to_string(playerArr[i]._const));
        list->SetItem(i, 6, std::to_string(playerArr[i]._int));
        list->SetItem(i, 7, std::to_string(playerArr[i].wis));
        list->SetItem(i, 8, std::to_string(playerArr[i].cha));
    }
}

bool isPrefixOfWord(std::string sentence, wxString& searchWord)
{
    if (sentence.length() < searchWord.length())
        return false;
    std::transform(sentence.begin(), sentence.end(), sentence.begin(),
        [](unsigned char c) { return std::tolower(c); });

    std::transform(searchWord.begin(), searchWord.end(), searchWord.begin(),
        [](unsigned char c) { return std::tolower(c); });

    for (int i = 0; i < searchWord.size(); i++)
    {
        if (searchWord[i] != sentence[i])
            return false;
    }
    return true;
}

void mainFrame::playMusic(wxString name)
{
    if(!name)
        wxLogDebug("Music is null");
    else
    {
        for (int i = 0; i < musicArr.size(); i++)
        {
            if (name == musicArr[i].name)
            {
                std::wstring temp = std::wstring(musicArr[i].url.begin(), musicArr[i].url.end());
                LPCWSTR url = temp.c_str();
                ShellExecute(NULL, 0, url, 0, 0, SW_SHOW);
                wxLogStatus(musicArr[i].url);
            }

        }
    }
}

mainFrame::mainFrame(const wxString& title) : wxFrame(nullptr, wxID_ANY, title)
{
    srand(time(NULL));
    // creating background panel
    wxPanel* selectPanel = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(100, 100));
    selectPanel->SetBackgroundColour(wxColour(50, 50, 100));
    CreateStatusBar();

    // switching between windows
    wxNotebook* main = new wxNotebook(selectPanel, LIST_BOX_ID, wxDefaultPosition, wxSize(200, 200), wxNB_TOP | wxNB_FIXEDWIDTH);
    main->Bind(wxEVT_NOTEBOOK_PAGE_CHANGING, &mainFrame::onChangeWithoutSave, this);

    // CTRL+S save shortcut
    wxAcceleratorEntry entries[1];
    entries[0].Set(wxACCEL_CTRL, (int)'S', BUTTON_ID);
    wxAcceleratorTable accel(1, entries);
    main->SetAcceleratorTable(accel);

    readData();

	// -players tab-
	wxWindow* players = new wxWindow(main, wxID_ANY);
	players->SetBackgroundColour(wxColour(100, 100, 100));
   
    // sizer for players tab
    wxBoxSizer* playerSizer = new wxBoxSizer(wxVERTICAL);

    // creating list for displaying players' stats
    wxListView *pBox = new wxListView(players, LIST_CTRL_ID, wxDefaultPosition, wxDefaultSize, wxLC_REPORT);
    playerSizer->Add(pBox, 0, wxEXPAND | wxALL, 10);

    createPlayersTab(pBox);

    // binding onPlayerSelected to selecting item from players list
    pBox->Bind(wxEVT_LIST_ITEM_SELECTED, &mainFrame::onPlayerSelected, this);

    // Box for allowing DM to take player specific notes
    notesBox = new wxTextCtrl(players, TEXT_BOX_ID, wxEmptyString, wxPoint(0,300), wxSize(100,100), wxTE_MULTILINE);
    playerSizer->Add(notesBox, 1, wxEXPAND | wxALL, 10);
    notesBox->Bind(wxEVT_TEXT, &mainFrame::onTextWriten, this);

    // Save button for notes
    wxButton* saveButton = new wxButton(players, BUTTON_ID, "Save");
    playerSizer->Add(saveButton, 0, wxEXPAND | wxALL, 5);

    // binding onPlayerSaveButtonClicked to save button
    saveButton->Bind(wxEVT_BUTTON, &mainFrame::onPlayersSaveButtonClicked, this);

    // activating sizer
    players->SetSizerAndFit(playerSizer);



    // -musics tab-
	wxWindow* music = new wxWindow(main, wxID_ANY);
	music->SetBackgroundColour(wxColour(100, 200, 100));

    // sizer for music tab
    wxBoxSizer* musicSizer = new wxBoxSizer(wxVERTICAL);

    // search box
    searchBox = new wxTextCtrl(music, TEXT_BOX_ID, wxEmptyString);
    musicSizer->Add(searchBox, 0, wxEXPAND | wxALL, 5);

    // binding event to search box
    searchBox->Bind(wxEVT_TEXT, &mainFrame::onMusicSearch, this);

    // categories of musics
    wxArrayString categories;
    categories.push_back("All");
    categories.push_back("Calm");
    categories.push_back("Sad");
    categories.push_back("Character Deaths");
    categories.push_back("Idle");
    categories.push_back("Envoirment");
    categories.push_back("Battle");
    categories.push_back("Character Specific");
    
    // Category selector
    wxChoice* categorySelecter = new wxChoice(music, CHOICE_ID, wxPoint(100,0), wxDefaultSize, categories);
    musicSizer->Add(categorySelecter, 0, wxEXPAND | wxALL, 5);

    // display musics of selected category
    categorySelecter->Bind(wxEVT_CHOICE, &mainFrame::onMusicCategorySelected, this);

    // Display music names and notes about musics
    musicBox = new wxListView(music, LIST_CTRL_ID, wxPoint(200,0), wxDefaultSize, wxLC_REPORT);
    musicSizer->Add(musicBox, 1, wxEXPAND | wxALL, 10);

    // add music columns
    musicBox->AppendColumn("Music Name");
    musicBox->SetColumnWidth(0, 300);
    musicBox->AppendColumn("Notes");
    musicBox->SetColumnWidth(1, 240);
    musicBox->Bind(wxEVT_LIST_ITEM_SELECTED, &mainFrame::onMusicSelected, this);

    // random music button
    wxButton* randomMusicButton = new wxButton(music, BUTTON_ID, "Random Music", wxPoint(300, 0));
    musicSizer->Add(randomMusicButton, 0, wxEXPAND | wxALL, 5);
    randomMusicButton->Bind(wxEVT_BUTTON, &mainFrame::randomMusic, this);

    // activate the music sizer
    music->SetSizerAndFit(musicSizer);



    // -spells tab-
	wxWindow* spells = new wxWindow(main, wxID_ANY);
	spells->SetBackgroundColour(wxColour(200, 200, 100));
    wxButton* spellButton = new wxButton(spells, BUTTON_ID, "To DnD Beyond", wxDefaultPosition, wxSize(300,100));
    spellButton->Bind(wxEVT_BUTTON, &mainFrame::onSpellsButtonClicked, this);

    wxBoxSizer* spellSizer = new wxBoxSizer(wxVERTICAL);

    spellSizer->Add(spellButton, 0, wxALIGN_CENTRE);

    spells->SetSizerAndFit(spellSizer);



    // -classes tab-
	wxWindow* classes = new wxWindow(main, wxID_ANY);
	classes->SetBackgroundColour(wxColour(100, 200, 200));
    wxButton* classesButton = new wxButton(classes, BUTTON_ID, "To DnD Beyond", wxDefaultPosition, wxSize(300, 100));
    classesButton->Bind(wxEVT_BUTTON, &mainFrame::onClassesButtonClicked, this);

    wxBoxSizer* classesSizer = new wxBoxSizer(wxVERTICAL);

    classesSizer->Add(classesButton, 0, wxALIGN_CENTRE);

    classes->SetSizerAndFit(classesSizer);

	wxBoxSizer* generalSizer = new wxBoxSizer(wxHORIZONTAL);

	generalSizer->Add(main, 1, wxEXPAND);

	main->AddPage(players, "Players", true);
	main->AddPage(music, "Music", false);
	main->AddPage(spells, "Spells", false);
	main->AddPage(classes, "Classes", false);

	selectPanel->SetSizerAndFit(generalSizer);
}

void mainFrame::onPlayerSelected(wxListEvent &event)
{
    selectedPlayer = event.GetText();
    wxString note = "";
    for(int i = 0; i <playerArr.size(); i++)
    {
        if (playerArr[i].playerName == selectedPlayer)
            note = playerArr[i].notes;
    }
    notesBox->ChangeValue(note);
    
}

void mainFrame::onPlayersSaveButtonClicked(wxCommandEvent &event)
{
    if (!saveAction())
        wxLogStatus("Save Failed");
}

void mainFrame::onChangeWithoutSave(wxBookCtrlEvent& event)
{
    if (change)
    {
        if (!saveAction())
            wxLogDebug("Player File Not Found");;
        change = false;
    }
    else
        event.Skip();
}

void mainFrame::onTextWriten(wxCommandEvent &event)
{
    wxLogStatus("Not Saved");
    change = true;
}

void mainFrame::onMusicCategorySelected(wxCommandEvent& event)
{
    wxString category = event.GetString();
    musicBox->DeleteAllItems();
    int j = 0;
    if (category == "All") 
    {
        for (int i = 0; i < musicArr.size(); i++)
        {
            musicBox->InsertItem(i, musicArr[i].name);
            musicBox->SetItem(i, 1, musicArr[i]._notes);
        }
    }
    for(int i = 0; i < musicArr.size(); i++)
    {
        if (category == musicArr[i].mood) {
            musicBox->InsertItem(j, musicArr[i].name);
            musicBox->SetItem(j, 1, musicArr[i]._notes);
            j++;
        }
    }
}   

void mainFrame::onMusicSearch(wxCommandEvent &event)
{
    wxString name = event.GetString();
    musicBox->DeleteAllItems();
    int j = 0;
    for(int i = 0; i < musicArr.size(); i++)
    {
        if(isPrefixOfWord(musicArr[i].name, name))
        {
            musicBox->InsertItem(j, musicArr[i].name);
            musicBox->SetItem(j, 1, musicArr[i]._notes);
            j++;
        }
    }
}

void mainFrame::onMusicSelected(wxListEvent& event)
{
    wxString name = event.GetText();
    if(!name)
        playMusic(name);
}

void mainFrame::randomMusic(wxCommandEvent& event)
{
    long size = musicBox->GetItemCount();
    if (size > 0)
    {
        int r = rand() % size;
        wxString name = musicBox->GetItemText(r, 0);
        playMusic(name);
    }
    else
        event.Skip();
}

void mainFrame::onSpellsButtonClicked(wxCommandEvent &event)
{
    ShellExecute(NULL, 0, L"https://www.dndbeyond.com/spells", 0, 0, SW_SHOW);
}

void mainFrame::onClassesButtonClicked(wxCommandEvent &event)
{
    ShellExecute(NULL, 0, L"https://www.dndbeyond.com/classes", 0, 0, SW_SHOW);
}