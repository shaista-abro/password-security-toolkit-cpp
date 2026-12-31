
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <array>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <stdexcept>

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <bcrypt.h>

using namespace std;

// ================= PASSWORD ANALYSIS =================

struct Report {
    int score = 0;
    bool upper = false;
    bool lower = false;
    bool digit = false;
    bool symbol = false;
    bool predictable = false;
    string rating;
};

Report analyze(const string& p) {
    Report r;
    string lower = p;

    for (unsigned char c : p) {
        r.upper |= !!isupper(c);
        r.lower |= !!islower(c);
        r.digit |= !!isdigit(c);
        r.symbol |= !!ispunct(c);
    }

    for (char& c : lower)
        c = char(tolower(static_cast<unsigned char>(c)));

    for (const char* pattern : {
        "password", "123456", "qwerty",
        "abcdef", "letmein", "admin123",
        "iloveyou", "welcome123"
    }) {
        if (lower.find(pattern) != string::npos)
            r.predictable = true;
    }

    if (set<char>(p.begin(), p.end()).size() < 5)
        r.predictable = true;

    for (size_t i = 3; i < p.size(); i++) {
        if (p[i] == p[i - 1] &&
            p[i] == p[i - 2] &&
            p[i] == p[i - 3])
            r.predictable = true;
    }

    for (size_t unit = 1; unit <= p.size() / 2; unit++) {
        if (p.size() % unit)
            continue;

        bool repeat = true;

        for (size_t i = unit; i < p.size(); i++) {
            if (p[i] != p[i % unit]) {
                repeat = false;
                break;
            }
        }

        if (repeat) {
            r.predictable = true;
            break;
        }
    }

    int groups = r.upper + r.lower + r.digit + r.symbol;

    r.score = int(min<size_t>(p.size(), 20)) * 4
              + groups * 5;

    if (r.predictable || p.size() < 8)
        r.score = min(r.score, 29);
    else if (p.size() < 15)
        r.score = min(r.score, 69);

    r.rating = r.score < 30 ? "WEAK" :
               r.score < 70 ? "MEDIUM" :
               "STRONG (Estimated)";

    return r;
}

// ================= RANDOM GENERATION =================

unsigned char randomByte() {
    unsigned char b = 0;

    static HMODULE library = LoadLibraryA("bcrypt.dll");

    if (!library)
        throw runtime_error("Random source unavailable.");

    static auto rng =
        reinterpret_cast<decltype(&BCryptGenRandom)>(
            GetProcAddress(library, "BCryptGenRandom")
        );

    if (!rng || rng(nullptr, &b, 1,
        BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0)
        throw runtime_error("Random generation failed.");

    return b;
}

size_t choose(size_t n) {
    if (!n || n > 256)
        throw invalid_argument("Invalid character group.");

    size_t limit = 256 - 256 % n;
    size_t value;

    do {
        value = randomByte();
    } while (value >= limit);

    return value % n;
}

string generate(int length, const string& alphabet) {
    string result;

    for (int i = 0; i < length; i++)
        result += alphabet[choose(alphabet.size())];

    return result;
}

// ================= PASSPHRASE GENERATOR =================

const vector<string> WORDS = {
    "apple","apricot","arrow","atlas",
    "autumn","bamboo","beach","berry",
    "birch","blossom","blue","breeze",
    "brook","cactus","canyon","cedar",
    "cherry","cloud","clover","cocoa",
    "comet","coral","cotton","crystal",
    "daisy","dawn","delta","desert",
    "dolphin","dove","drift","dune",
    "eagle","earth","echo","ember",
    "fern","field","finch","flame",
    "forest","frost","garden","garnet",
    "ginger","glacier","globe","gold",
    "grape","grass","harbor","hazel",
    "heron","hill","honey","iris",
    "island","ivory","jade","jasmine",
    "juniper","lake","lantern","leaf",
    "lemon","lilac","lily","lime",
    "lotus","lunar","maple","meadow",
    "melon","mint","mist","moon",
    "moss","night","oasis","ocean",
    "olive","onyx","orange","orchid",
    "otter","peach","pearl","pepper",
    "pine","planet","plum","poppy",
    "prairie","quartz","rain","raven",
    "reef","river","robin","rose",
    "ruby","sage","sand","shell",
    "sky","snow","solar","sparrow",
    "spring","star","stone","storm",
    "summer","sun","teal","thistle",
    "tide","tiger","topaz","trail",
    "tulip","valley","violet","wave",
    "willow","wind","winter","wren"
};

string passphrase(int n) {
    string p;

    for (int i = 0; i < n; i++) {
        if (i)
            p += "-";

        p += WORDS[choose(WORDS.size())];
    }

    return p;
}

string entropy(int n, size_t alphabet) {
    ostringstream out;

    out << fixed << setprecision(2)
        << n * log2(double(alphabet));

    return out.str() + " bits";
}

bool meetsPolicy(const string& p, int n,
                 bool digit, bool symbol) {
    Report r = analyze(p);

    return p.size() >= size_t(n)
        && (!digit || r.digit)
        && (!symbol || r.symbol);
}

// ================= GUI COLORS =================

constexpr COLORREF BB_BG = RGB(9,19,33);
constexpr COLORREF BB_SIDEBAR = RGB(15,28,47);
constexpr COLORREF BB_PANEL = RGB(21,40,60);
constexpr COLORREF BB_INPUT_COLOR = RGB(8,18,30);
constexpr COLORREF BB_BORDER = RGB(45,68,90);

constexpr COLORREF BB_TEXT = RGB(236,244,252);
constexpr COLORREF BB_MUTED = RGB(159,184,205);
constexpr COLORREF BB_CYAN = RGB(54,215,241);
constexpr COLORREF BB_PURPLE = RGB(177,140,255);
constexpr COLORREF BB_GREEN = RGB(93,224,175);
constexpr COLORREF BB_AMBER = RGB(255,209,102);
constexpr COLORREF BB_RED = RGB(255,122,143);

// ================= GUI VARIABLES =================

constexpr int NAV = 100;
constexpr int ACTION = 201;
constexpr int REVEAL = 202;
constexpr int TOGGLE = 220;
constexpr int QUIZ_A = 240;
constexpr int QUIZ_B = 241;

constexpr int W = 1000;
constexpr int H = 680;

HWND win = nullptr;
HWND resultBox = nullptr;
HWND field1 = nullptr;
HWND field2 = nullptr;

HWND revealButton = nullptr;
HWND quizQuestion = nullptr;
HWND quizA = nullptr;
HWND quizB = nullptr;
HWND quizFeedback = nullptr;

HFONT font = nullptr;
HFONT titleFont = nullptr;
HFONT smallFont = nullptr;
HFONT monoFont = nullptr;

HBRUSH bgBrush = nullptr;
HBRUSH inputBrush = nullptr;

vector<HWND> pageControls;

array<HWND,8> nav{};
array<HWND,4> toggleButtons{};

bool groupOn[4] = {true,true,true,true};

bool reveal = false;
bool policyDigit = true;
bool policySymbol = false;

int page = 0;
int analyzedCount = 0;
int generatedCount = 0;
int quizBest = 0;

int barA = -1;
int barB = -1;
int quizIndex = 0;
int quizScore = 0;

string barTextA;
string barTextB;

// ================= MENU DATA =================

const char* menu[] = {
    "Strength Checker",
    "Password Generator",
    "Passphrase Generator",
    "PIN Generator",
    "Compare Passwords",
    "Policy Checker",
    "Cybersecurity Quiz",
    "Security Guide"
};

const char* subtitles[] = {
    "Analyze a sample password and view its strength estimate.",
    "Generate random passwords with custom character groups.",
    "Build a passphrase using randomly selected words.",
    "Generate numeric PIN samples.",
    "Compare two sample passwords side by side.",
    "Check a sample against your custom requirements.",
    "Test your knowledge with five interactive questions.",
    "Learn good habits for protecting your accounts."
};

// ================= QUIZ DATA =================

const char* questions[] = {
    "Which is safer?",
    "What does MFA add?",
    "Where should passwords be stored?",
    "Does adding a symbol guarantee a strong password?",
    "Should real passwords appear in tutorials?"
};

const char* answersA[] = {
    "Reuse passwords",
    "Another verification factor",
    "Public notes",
    "Yes",
    "No"
};

const char* answersB[] = {
    "Use unique passwords",
    "A public password",
    "Trusted password manager",
    "No",
    "Yes"
};

const int correct[] = {1,0,1,1,0};

// ================= GUI COMPONENTS =================

HFONT makeFont(int height, int weight, const char* family) {
    return CreateFontA(
        -height,0,0,0,weight,
        FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        family
    );
}

HWND control(
    const char* cls,
    const string& text,
    DWORD style,
    int x,int y,int w,int h,
    int id = 0,
    HFONT f = nullptr,
    bool temporary = true
) {
    HWND c = CreateWindowExA(
        0,cls,text.c_str(),
        WS_CHILD | WS_VISIBLE | style,
        x,y,w,h,win,
        reinterpret_cast<HMENU>(
            static_cast<INT_PTR>(id)
        ),
        GetModuleHandleA(nullptr),
        nullptr
    );

    SendMessageA(
        c,WM_SETFONT,
        reinterpret_cast<WPARAM>(f ? f : font),
        TRUE
    );

    if (temporary)
        pageControls.push_back(c);

    return c;
}

HWND label(const string& text,
           int x,int y,int w,int h,
           HFONT f = nullptr) {
    return control(
        "STATIC",text,SS_LEFT,
        x,y,w,h,0,f
    );
}

HWND button(const string& text,int id,
            int x,int y,int w,int h,
            bool temporary = true) {
    return control(
        "BUTTON",text,
        BS_OWNERDRAW | WS_TABSTOP,
        x,y,w,h,id,font,temporary
    );
}

HWND edit(const string& text,
          int x,int y,int w,int h,
          bool masked = false) {
    HWND e = control(
        "EDIT",text,
        WS_BORDER | ES_AUTOHSCROLL |
        WS_TABSTOP |
        (masked ? ES_PASSWORD : 0),
        x,y,w,h
    );

    SendMessageA(e,EM_SETLIMITTEXT,256,0);

    return e;
}

string getText(HWND c) {
    if (!c)
        return "";

    int n = GetWindowTextLengthA(c);

    vector<char> data(size_t(n) + 1);

    GetWindowTextA(c,data.data(),n + 1);

    return string(data.data());
}

void output(const string& value) {
    string text;

    for (char c : value) {
        if (c == '\n')
            text += '\r';

        text += c;
    }

    SetWindowTextA(resultBox,text.c_str());
}

void makeOutput(int y = 356,int h = 245) {
    label(
        "RESULT / DETAILS",
        260,y-30,700,25,smallFont
    );

    resultBox = control(
        "EDIT",
        "Your results will appear here.",
        WS_BORDER | ES_MULTILINE |
        ES_AUTOVSCROLL | ES_READONLY |
        WS_VSCROLL,
        260,y,700,h,0,monoFont
    );
}

int readInt(HWND field,int low,int high) {
    istringstream in(getText(field));

    int n;
    char extra;

    if (!(in >> n) || in >> extra ||
        n < low || n > high) {
        throw invalid_argument(
            "Enter a whole number between " +
            to_string(low) + " and " +
            to_string(high) + "."
        );
    }

    return n;
}

void refresh() {
    InvalidateRect(win,nullptr,TRUE);
}

void setBars(const Report& a,
             const Report* b = nullptr) {
    barA = a.score;
    barTextA = a.rating;

    barB = b ? b->score : -1;
    barTextB = b ? b->rating : "";

    refresh();
}

void clearPage() {
    for (HWND h : pageControls)
        DestroyWindow(h);

    pageControls.clear();

    field1 = field2 = resultBox = nullptr;
    revealButton = quizQuestion = nullptr;
    quizA = quizB = quizFeedback = nullptr;

    toggleButtons.fill(nullptr);

    barA = barB = -1;
    reveal = false;
}

// ================= TOGGLE BUTTONS =================

void toggleLabels() {
    const char* names[] = {
        "Uppercase","Lowercase",
        "Numbers","Symbols"
    };

    if (page == 1) {
        for (int i = 0; i < 4; i++) {
            if (toggleButtons[i]) {
                string text =
                    string(names[i]) + ": " +
                    (groupOn[i] ? "ON" : "OFF");

                SetWindowTextA(
                    toggleButtons[i],text.c_str()
                );

                InvalidateRect(
                    toggleButtons[i],nullptr,TRUE
                );
            }
        }
    }

    if (page == 5) {
        SetWindowTextA(
            toggleButtons[0],
            policyDigit ?
            "Require numbers: YES" :
            "Require numbers: NO"
        );

        SetWindowTextA(
            toggleButtons[1],
            policySymbol ?
            "Require symbols: YES" :
            "Require symbols: NO"
        );

        InvalidateRect(toggleButtons[0],nullptr,TRUE);
        InvalidateRect(toggleButtons[1],nullptr,TRUE);
    }
}

// ================= QUIZ SYSTEM =================

void nextQuiz() {
    if (quizIndex == 5) {
        string score =
            "Quiz complete! " +
            to_string(quizScore) + "/5 (" +
            to_string(quizScore * 20) + "%)";

        SetWindowTextA(quizQuestion,score.c_str());

        ShowWindow(quizA,SW_HIDE);
        ShowWindow(quizB,SW_HIDE);

        string feedback =
            getText(quizFeedback) +
            "\r\nKeep Learning. Keep Building. Keep Blooming!";

        SetWindowTextA(
            quizFeedback,feedback.c_str()
        );

        quizBest = max(quizBest,quizScore);
        refresh();

        return;
    }

    string q =
        "Question " + to_string(quizIndex+1) +
        " of 5\r\n" + questions[quizIndex];

    SetWindowTextA(quizQuestion,q.c_str());
    SetWindowTextA(quizA,answersA[quizIndex]);
    SetWindowTextA(quizB,answersB[quizIndex]);

    ShowWindow(quizA,SW_SHOW);
    ShowWindow(quizB,SW_SHOW);
}

// ================= GUI PAGES =================

void openPage(int p) {
    clearPage();

    page = p;

    label(menu[p],260,34,700,44,titleFont);
    label(subtitles[p],260,85,700,38,smallFont);

    if (p == 0 || p == 4) {
        label(
            p == 0 ?
            "SAMPLE PASSWORD" :
            "SAMPLE PASSWORD A",
            260,135,620,25,smallFont
        );

        field1 = edit("",260,165,535,36,true);

        revealButton = button(
            "Show input",REVEAL,808,165,152,36
        );

        if (p == 4) {
            label(
                "SAMPLE PASSWORD B",
                260,211,700,23,smallFont
            );

            field2 = edit("",260,240,700,36,true);
        }

        button(
            p == 0 ?
            "Analyze Password" :
            "Compare Passwords",
            ACTION,260,p == 0 ? 222 : 292,
            235,42
        );

        makeOutput(
            p == 0 ? 392 : 483,
            p == 0 ? 210 : 119
        );

        output(
            "Use demonstration inputs only. "
            "Do not enter real account passwords."
        );
    }

    else if (p == 1) {
        label(
            "LENGTH (15-128)",
            260,132,325,25,smallFont
        );

        field1 = edit("20",260,160,325,36);

        label(
            "NUMBER OF SAMPLES (1-10)",
            615,132,345,25,smallFont
        );

        field2 = edit("1",615,160,345,36);

        for (int i = 0; i < 4; i++) {
            toggleButtons[i] = button(
                "",TOGGLE+i,
                260+(i%2)*355,
                215+(i/2)*45,
                345,38
            );
        }

        toggleLabels();

        button(
            "Generate Passwords",
            ACTION,260,312,250,39
        );

        makeOutput(397,205);
    }

    else if (p == 2 || p == 3) {
        label(
            p == 2 ?
            "WORD COUNT (10-16)" :
            "PIN LENGTH (6-12)",
            260,137,700,28,smallFont
        );

        field1 = edit(
            p == 2 ? "10" : "6",
            260,170,300,37
        );

        button(
            p == 2 ?
            "Generate Passphrase" :
            "Generate PIN",
            ACTION,260,225,240,42
        );

        makeOutput(340,260);

        output(
            p == 2 ?
            "128-word educational dictionary." :
            "For demonstration only. "
            "A PIN is not an account password."
        );
    }

    else if (p == 5) {
        label(
            "REQUIRED MINIMUM LENGTH",
            260,131,700,25,smallFont
        );

        field1 = edit("15",260,160,300,36);

        toggleButtons[0] =
            button("",TOGGLE,260,213,345,39);

        toggleButtons[1] =
            button("",TOGGLE+1,615,213,345,39);

        toggleLabels();

        label(
            "SAMPLE PASSWORD",
            260,265,700,25,smallFont
        );

        field2 = edit("",260,295,535,36,true);

        revealButton = button(
            "Show input",REVEAL,808,295,152,36
        );

        button(
            "Check Custom Policy",
            ACTION,260,348,240,42
        );

        makeOutput(438,163);
    }

    else if (p == 6) {
        quizIndex = 0;
        quizScore = 0;

        quizQuestion =
            label("",260,151,700,86,font);

        quizA = button("",QUIZ_A,260,248,700,47);
        quizB = button("",QUIZ_B,260,307,700,47);

        quizFeedback = label(
            "Choose an answer to continue.",
            260,373,700,61,font
        );

        button(
            "Restart Quiz",
            ACTION,260,463,200,42
        );

        nextQuiz();
    }

    else {
        makeOutput(169,432);

        output(
            "PASSWORD SECURITY GUIDE\n\n"
            "01  Use long, unique passwords.\n\n"
            "02  Avoid predictable patterns.\n\n"
            "03  Enable multi-factor authentication.\n\n"
            "04  Use a trusted password manager.\n\n"
            "05  Never reuse or share passwords.\n\n"
            "06  Use only sample data in demonstrations.\n\n"
            "This educational tool does not check breach databases.\n"
            "Passwords are not intentionally saved.\n"
            "Revealed inputs and outputs are visible."
        );
    }

    for (HWND n : nav)
        if (n)
            InvalidateRect(n,nullptr,TRUE);

    refresh();
}

// ================= BUTTON FUNCTIONALITY =================

string yes(bool b) {
    return b ? "Yes" : "No";
}

void perform() {
    try {
        string p,alphabet,details;

        Report r;
        int n,c;

        switch (page) {

            case 0:
                p = getText(field1);
                r = analyze(p);

                analyzedCount++;

                setBars(r);

                details =
                    "Length (bytes): " + to_string(p.size()) +
                    "\nUppercase: " + yes(r.upper) +
                    "\nLowercase: " + yes(r.lower) +
                    "\nNumbers: " + yes(r.digit) +
                    "\nSymbols: " + yes(r.symbol) +
                    "\nPredictable Pattern: " +
                    yes(r.predictable) + "\n\n";

                if (p.size() < 15)
                    details +=
                        "- Choose at least 15 characters.\n";

                if (r.predictable)
                    details +=
                        "- Avoid predictable patterns.\n";

                details +=
                    "- Use unique passwords.\n"
                    "Educational estimate only.";

                output(details);
                break;

            case 1:
                n = readInt(field1,15,128);
                c = readInt(field2,1,10);

                if (groupOn[0])
                    alphabet += "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

                if (groupOn[1])
                    alphabet += "abcdefghijklmnopqrstuvwxyz";

                if (groupOn[2])
                    alphabet += "0123456789";

                if (groupOn[3])
                    alphabet += "!@#$%^&*()-_=+?";

                if (alphabet.empty())
                    throw invalid_argument(
                        "Select at least one character group."
                    );

                details = "GENERATED SAMPLES:\n\n";

                for (int i = 0; i < c; i++) {
                    details +=
                        to_string(i+1) + ". " +
                        generate(n,alphabet) + "\n";
                }

                details +=
                    "\nRandom selection entropy per sample: " +
                    entropy(n,alphabet.size()) +
                    "\nNot every selected group is "
                    "guaranteed to appear.";

                generatedCount += c;

                output(details);
                break;

            case 2:
                n = readInt(field1,10,16);

                generatedCount++;

                output(
                    "Generated Sample Passphrase:\n\n" +
                    passphrase(n) +
                    "\n\nRandom Selection Entropy: " +
                    entropy(n,WORDS.size()) +
                    "\nSmall demo dictionary. "
                    "Use a trusted password manager for real accounts."
                );

                break;

            case 3:
                n = readInt(field1,6,12);

                generatedCount++;

                output(
                    "Generated Sample PIN: " +
                    generate(n,"0123456789") +
                    "\n\nRandom Selection Entropy: " +
                    entropy(n,10) +
                    "\nA PIN is not an account password."
                );

                break;

            case 4: {
                Report a = analyze(getText(field1));
                Report b = analyze(getText(field2));

                analyzedCount += 2;

                setBars(a,&b);

                output(
                    a.score == b.score ?
                    "Same estimated score." :
                    a.score > b.score ?
                    "Sample A has the higher estimated score." :
                    "Sample B has the higher estimated score."
                );

                break;
            }

            case 5:
                n = readInt(field1,1,128);
                p = getText(field2);
                r = analyze(p);

                output(
                    string(
                        meetsPolicy(
                            p,n,policyDigit,policySymbol
                        ) ?
                        "CUSTOM POLICY: PASS" :
                        "CUSTOM POLICY: FAIL"
                    ) +
                    "\n\nLength: " +
                    to_string(p.size()) +
                    " / required " + to_string(n) +
                    "\nHas number: " + yes(r.digit) +
                    "\nHas symbol: " + yes(r.symbol) +
                    "\n\nPassing rules does not guarantee security."
                );

                break;

            case 6:
                quizIndex = 0;
                quizScore = 0;

                SetWindowTextA(
                    quizFeedback,
                    "Choose an answer to continue."
                );

                nextQuiz();
                break;
        }

        refresh();

    } catch (const exception& e) {
        if (resultBox)
            output(
                string("Please check input:\n") +
                e.what()
            );
    }
}

// ================= SHOW / HIDE PASSWORD =================

void revealInput() {
    reveal = !reveal;

    HWND targets[2] = {
        page == 5 ? field2 : field1,
        page == 4 ? field2 : nullptr
    };

    for (HWND e : targets) {
        if (e) {
            SendMessageA(
                e,EM_SETPASSWORDCHAR,
                reveal ? 0 : '*',0
            );

            InvalidateRect(e,nullptr,TRUE);
        }
    }

    if (revealButton)
        SetWindowTextA(
            revealButton,
            reveal ? "Hide input" : "Show input"
        );
}

// ================= GUI DRAWING =================

void fill(HDC dc,RECT r,COLORREF col) {
    HBRUSH brush = CreateSolidBrush(col);

    FillRect(dc,&r,brush);

    DeleteObject(brush);
}

void textAt(
    HDC dc,
    const string& text,
    RECT r,
    COLORREF color,
    HFONT f,
    UINT flags = DT_LEFT | DT_VCENTER | DT_SINGLELINE
) {
    SetBkMode(dc,TRANSPARENT);
    SetTextColor(dc,color);

    HGDIOBJ old = SelectObject(dc,f);

    DrawTextA(dc,text.c_str(),int(text.size()),&r,flags);

    SelectObject(dc,old);
}

void bar(HDC dc,int y,int score,const string& caption) {
    if (score < 0)
        return;

    COLORREF col =
        score < 30 ? BB_RED :
        score < 70 ? BB_AMBER : BB_GREEN;

    fill(dc,{260,y+28,960,y+42},BB_BORDER);

    if (score)
        fill(
            dc,
            {260,y+28,260+700*score/100,y+42},
            col
        );

    textAt(
        dc,
        caption + "   " + to_string(score) + "/100",
        {260,y,960,y+25},
        col,font
    );
}

// ================= WINDOW PROCEDURE =================

LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM wp,LPARAM lp) {
    switch (msg) {

        case WM_CREATE: {
            win = h;

            font = makeFont(17,FW_NORMAL,"Segoe UI");

            titleFont =
                makeFont(29,FW_SEMIBOLD,"Segoe UI");

            smallFont =
                makeFont(14,FW_SEMIBOLD,"Segoe UI");

            monoFont =
                makeFont(15,FW_NORMAL,"Consolas");

            bgBrush = CreateSolidBrush(BB_BG);

            inputBrush =
                CreateSolidBrush(BB_INPUT_COLOR);

            for (int i = 0; i < 8; i++)
                nav[i] = button(
                    menu[i],NAV+i,
                    17,135+i*48,208,40,false
                );

            button(
                "Exit Toolkit",NAV+8,
                17,536,208,42,false
            );

            openPage(0);

            return 0;
        }

        case WM_COMMAND: {
            int id = LOWORD(wp);

            if (HIWORD(wp) != BN_CLICKED)
                return 0;

            if (id >= NAV && id < NAV+8) {
                openPage(id-NAV);
                return 0;
            }

            if (id == NAV+8) {
                DestroyWindow(h);
                return 0;
            }

            if (id == ACTION) {
                perform();
                return 0;
            }

            if (id == REVEAL) {
                revealInput();
                return 0;
            }

            if (id >= TOGGLE && id < TOGGLE+4) {
                if (page == 1)
                    groupOn[id-TOGGLE] =
                        !groupOn[id-TOGGLE];

                if (page == 5) {
                    if (id == TOGGLE)
                        policyDigit = !policyDigit;

                    else if (id == TOGGLE+1)
                        policySymbol = !policySymbol;
                }

                toggleLabels();

                return 0;
            }

            if ((id == QUIZ_A || id == QUIZ_B)
                && page == 6 && quizIndex < 5) {

                bool right =
                    (id == QUIZ_B ? 1 : 0)
                    == correct[quizIndex];

                if (right)
                    quizScore++;

                string feedback =
                    right ?
                    "Correct!" :
                    "Incorrect. Correct answer: ";

                if (!right)
                    feedback += correct[quizIndex] ?
                        answersB[quizIndex] :
                        answersA[quizIndex];

                SetWindowTextA(
                    quizFeedback,feedback.c_str()
                );

                quizIndex++;

                nextQuiz();

                return 0;
            }

            return 0;
        }

        case WM_DRAWITEM: {
            auto* d =
                reinterpret_cast<DRAWITEMSTRUCT*>(lp);

            int id = int(d->CtlID);

            bool active =
                id >= NAV && id < NAV+8 &&
                id-NAV == page;

            COLORREF back =
                active ? RGB(28,65,86) : BB_PANEL;

            COLORREF fore = BB_TEXT;

            if (id == ACTION) {
                back = BB_CYAN;
                fore = BB_BG;
            }

            if (id == NAV+8)
                fore = BB_RED;

            if (id >= TOGGLE && id < TOGGLE+4) {
                bool on = page == 1 ?
                    groupOn[id-TOGGLE] :
                    id == TOGGLE ?
                    policyDigit : policySymbol;

                fore = on ? BB_GREEN : BB_MUTED;
            }

            if (d->itemState & ODS_SELECTED)
                back = RGB(46,78,103);

            fill(d->hDC,d->rcItem,back);

            HBRUSH edge = CreateSolidBrush(
                active ? BB_CYAN : BB_BORDER
            );

            FrameRect(d->hDC,&d->rcItem,edge);

            DeleteObject(edge);

            RECT tr = d->rcItem;

            tr.left += 12;
            tr.right -= 10;

            textAt(
                d->hDC,getText(d->hwndItem),
                tr,fore,font
            );

            if (d->itemState & ODS_FOCUS) {
                RECT f = d->rcItem;

                InflateRect(&f,-3,-3);

                DrawFocusRect(d->hDC,&f);
            }

            return TRUE;
        }

        case WM_CTLCOLORSTATIC: {
            HDC dc = reinterpret_cast<HDC>(wp);
            HWND c = reinterpret_cast<HWND>(lp);

            SetTextColor(dc,BB_TEXT);

            if (c == resultBox) {
                SetBkColor(dc,BB_INPUT_COLOR);

                return reinterpret_cast<LRESULT>(
                    inputBrush
                );
            }

            SetBkColor(dc,BB_BG);

            return reinterpret_cast<LRESULT>(bgBrush);
        }

        case WM_CTLCOLOREDIT: {
            HDC dc = reinterpret_cast<HDC>(wp);

            SetTextColor(dc,BB_TEXT);
            SetBkColor(dc,BB_INPUT_COLOR);

            return reinterpret_cast<LRESULT>(inputBrush);
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;

            HDC dc = BeginPaint(h,&ps);

            RECT r;

            GetClientRect(h,&r);

            fill(dc,r,BB_BG);
            fill(dc,{0,0,242,r.bottom},BB_SIDEBAR);
            fill(dc,{0,0,5,r.bottom},BB_CYAN);

            textAt(
                dc,"BYTE BLOOM",
                {17,31,225,71},
                BB_CYAN,titleFont
            );

            textAt(
                dc,"PASSWORD SECURITY",
                {19,75,225,99},
                BB_PURPLE,smallFont
            );

            textAt(
                dc,"TOOLKIT / C++",
                {19,99,225,121},
                BB_MUTED,smallFont
            );

            fill(dc,{260,119,960,120},BB_BORDER);

            if (page == 0)
                bar(dc,286,barA,barTextA);

            if (page == 4) {
                bar(dc,347,barA,"A: " + barTextA);
                bar(dc,397,barB,"B: " + barTextB);
            }

            fill(dc,{260,617,960,618},BB_BORDER);

            textAt(
                dc,
                "SESSION   Analyzed: " +
                to_string(analyzedCount) +
                "   Generated: " +
                to_string(generatedCount) +
                "   Best Quiz: " +
                to_string(quizBest) + "/5",
                {260,628,960,652},
                BB_MUTED,smallFont
            );

            textAt(
                dc,
                "Keep Learning.\n"
                "Keep Building.\n"
                "Keep Blooming!",
                {19,595,225,668},
                BB_CYAN,smallFont,
                DT_LEFT | DT_TOP | DT_WORDBREAK
            );

            EndPaint(h,&ps);

            return 0;
        }

        case WM_DESTROY:
            DeleteObject(font);
            DeleteObject(titleFont);
            DeleteObject(smallFont);
            DeleteObject(monoFont);
            DeleteObject(bgBrush);
            DeleteObject(inputBrush);

            PostQuitMessage(0);

            return 0;
    }

    return DefWindowProcA(h,msg,wp,lp);
}

// ================= MAIN FUNCTION =================

int main() {
    HINSTANCE instance = GetModuleHandleA(nullptr);

    WNDCLASSA wc = {};

    wc.lpfnWndProc = proc;
    wc.hInstance = instance;

    wc.hCursor = LoadCursor(nullptr,IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr,IDI_APPLICATION);

    wc.lpszClassName = "ByteBloomPasswordToolkit";

    if (!RegisterClassA(&wc))
        return 1;

    DWORD style =
        WS_OVERLAPPED |
        WS_CAPTION |
        WS_SYSMENU |
        WS_MINIMIZEBOX |
        WS_CLIPCHILDREN;

    RECT r = {0,0,W,H};

    AdjustWindowRect(&r,style,FALSE);

    HWND h = CreateWindowExA(
        0,
        wc.lpszClassName,
        "Byte Bloom | Password Security Toolkit",
        style,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        r.right-r.left,
        r.bottom-r.top,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!h)
        return 1;

    ShowWindow(h,SW_SHOW);

    UpdateWindow(h);

    MSG msg;

    while (GetMessageA(&msg,nullptr,0,0) > 0) {
        if (!IsDialogMessageA(h,&msg)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }

    return 0;
}
