// launcher.h -- the launcher window: choose the game folder and the program, then Play. The Game
// settings menu shows a page in the window in its place: Start (the car, course and skill the game
// starts with), Options (the game's speed and sound), Graphics (the game's window) and Key bindings (the
// game's keys).
#pragma once

#include <wx/frame.h>

#include <vector>

#include "game.h"
#include "keys.h"

class wxButton;
class wxCheckBox;
class wxChoice;
class wxSimplebook;
class wxSpinCtrl;
class wxStaticBitmap;
class wxStaticText;
class wxTextCtrl;

extern const char* const APP_TITLE;

class LauncherFrame : public wxFrame {
public:
    LauncherFrame();

private:
    wxWindow* CreateMainPage(wxWindow* parent);
    wxWindow* CreateStartPage(wxWindow* parent);
    wxWindow* CreateOptionsPage(wxWindow* parent);
    wxWindow* CreateGraphicsPage(wxWindow* parent);
    wxWindow* CreateKeysPage(wxWindow* parent);
    void CreateMenus();
#ifdef __WXMSW__
    WXLRESULT MSWWindowProc(WXUINT msg, WXWPARAM wParam, WXLPARAM lParam) override;
#endif
    void FitPage();
    // A Game settings page (PAGE_*) in place of the main one; Apply keeps and saves its changes,
    // Cancel puts back the values it had when it was opened.
    void OpenPage(int page);
    void ApplyPage();
    void CancelPage();
    void ClosePage();
    void Preferences();
    void SetTopmost(bool on);
    // Key bindings: a new key for action i, the buttons from edited_.
    void ChangeKey(int action);
    void ShowEditedKeys();

    // Reads the folder's cars and courses again and refills their lists, keeping the chosen ones
    // where they still exist.
    void Reload();
    // Checks the folder and the program and enables Play and the controls to match.
    void UpdateState();
    void BrowseFolder();
    void BrowseProgram();
    void Play();
    void About();
    void Save();

    wxTextCtrl* folder_ = nullptr;
    wxTextCtrl* program_ = nullptr;
    wxStaticBitmap* statusIcon_ = nullptr;
    wxStaticText* statusNote_ = nullptr;
    wxChoice* car_ = nullptr;     // "Default", then the cars
    wxChoice* course_ = nullptr;  // "Default", then the courses
    wxChoice* skill_ = nullptr;   // "Default", then 1..9
    wxSpinCtrl* speed_ = nullptr;
    wxChoice* sound_ = nullptr;
    wxChoice* scale_ = nullptr;
    wxCheckBox* fullscreen_ = nullptr;
    wxButton* play_ = nullptr;

    // The Start, Options and Graphics pages' values, kept when a page opens for Cancel.
    struct Values {
        wxString car, course;
        int skill = 0, speed = 0, sound = 0, scale = 0;
        bool fullscreen = false;
    };
    Values CurrentValues() const;
    void ShowValues(const Values& v);
    Values kept_;

    // The Key bindings page: one button per action.
    std::vector<wxButton*> keyButtons_;
    keys::Bindings bindings_;  // saved
    keys::Bindings edited_;    // on the Key bindings page

    Catalogue catalogue_;
    // The choices, kept while the lists are refilled; empty codes / 0 are "Default".
    wxString carCode_;
    wxString courseCode_;
    wxSimplebook* book_ = nullptr;
    bool topmost_ = false;
    bool loading_ = true;  // no edits are recorded while the window is built
};
