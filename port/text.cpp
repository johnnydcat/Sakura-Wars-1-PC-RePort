/* The port's own texts, in Japanese and in English: one table, in the order of port/text.h's TEXT_ numbers.

   Which language: g_port.english (the `language` setting of SAVE\port.ini, the settings' page, or -english).
   Japanese is the default, as the game is Japanese.

   How the Japanese is written here. The game draws text from strings in Shift-JIS (code page 932), and its own
   sources hold them as octal escapes. The port's files are plain ASCII/UTF-8 and no compiler is told a code page,
   so a Japanese string is written as UTF-16 code units in escapes (L"\x753B\x9762"), which every compiler reads
   the same, and is turned into code page 932 when it is first asked for. What it says is in the comment beside
   it: this file is UTF-8 with a byte order mark, so that Visual C++ reads the comments as that whatever the
   system's code page (without the mark it takes them for the system's, and warns). The English is ASCII, which is the same bytes in code page 932; an entry without
   English (0) is the same in both languages.

   To the translation: add a text by adding its TEXT_ number to port/text.h and its line here, in the same place.
   The game's 24-dot font is fixed-width, 24 dots a Japanese character and 12 a Latin one; the settings' page has
   216 dots for a label and 192 for a value. */
#include <windows.h>
#include "port.h"
#include "text.h"

namespace {

struct Text { const wchar_t* japanese; const char* english; };

const Text s_texts[TEXT_COUNT] = {
    /* TEXT_SETTINGS       */ { L"\x74B0\x5883\x8A2D\x5B9A", "Settings" },   /* 環境設定 (the main option menu's entry: at most 120 dots wide) */
    /* TEXT_DISPLAY        */ { L"\x753B\x9762\x30E2\x30FC\x30C9", "Display" },   /* 画面モード */
    /* TEXT_WINDOW         */ { L"\x30A6\x30A3\x30F3\x30C9\x30A6", "Window" },   /* ウィンドウ */
    /* TEXT_FULLSCREEN     */ { L"\x30D5\x30EB\x30B9\x30AF\x30EA\x30FC\x30F3", "Full screen" },   /* フルスクリーン */
    /* TEXT_WINDOW_SIZE    */ { L"\x30A6\x30A3\x30F3\x30C9\x30A6\x30B5\x30A4\x30BA", "Window size" },   /* ウィンドウサイズ */
    /* TEXT_AUTO           */ { L"\x81EA\x52D5", "Auto" },   /* 自動 */
    /* TEXT_TIMES          */ { L"%d\x500D", "x%d" },   /* %d倍 (a window size: %d times the game's 640x480) */
    /* TEXT_SMOOTH         */ { L"\x30B9\x30E0\x30FC\x30B8\x30F3\x30B0", "Smooth scaling" },   /* スムージング */
    /* TEXT_ASPECT         */ { L"\x753B\x9762\x6BD4\x7387", "Aspect ratio" },   /* 画面比率 */
    /* TEXT_ASPECT_KEEP    */ { L"\xFF14\xFF1A\xFF13", "4:3" },   /* ４：３ */
    /* TEXT_ASPECT_STRETCH */ { L"\x5F15\x304D\x4F38\x3070\x3057", "Stretch" },   /* 引き伸ばし */
    /* TEXT_INTEGER        */ { L"\x6574\x6570\x500D\x8868\x793A", "Integer scaling" },   /* 整数倍表示 */
    /* TEXT_REMEMBER       */ { L"\x30A6\x30A3\x30F3\x30C9\x30A6\x4F4D\x7F6E\x8A18\x61B6", "Remember window" },   /* ウィンドウ位置記憶 */
    /* TEXT_BACKGROUND     */ { L"\x975E\x30A2\x30AF\x30C6\x30A3\x30D6\x6642", "In background" },   /* 非アクティブ時 (what the game does while another program is the active one) */
    /* TEXT_RUN            */ { L"\x52D5\x4F5C", "Run" },   /* 動作 */
    /* TEXT_PAUSE          */ { L"\x505C\x6B62", "Pause" },   /* 停止 */
    /* TEXT_VOLUME         */ { L"\x97F3\x91CF", "Volume" },   /* 音量 */
    /* TEXT_PAD            */ { L"\x30B2\x30FC\x30E0\x30D1\x30C3\x30C9", "Game pad" },   /* ゲームパッド */
    /* TEXT_DEAD_ZONE      */ { L"\x30C7\x30C3\x30C9\x30BE\x30FC\x30F3", "Pad dead zone" },   /* デッドゾーン */
    /* TEXT_LANGUAGE       */ { L"\x8A00\x8A9E/Language", "Language" },   /* 言語/Language */
    /* TEXT_JAPANESE       */ { L"\x65E5\x672C\x8A9E", 0 },   /* 日本語 (the languages' names, each in its own language) */
    /* TEXT_ENGLISH        */ { L"English", 0 },
    /* TEXT_ON             */ { L"\xFF2F\xFF2E", "On" },   /* ＯＮ */
    /* TEXT_OFF            */ { L"\xFF2F\xFF26\xFF26", "Off" },   /* ＯＦＦ */
    /* TEXT_BACK           */ { L"\x623B\x308B", "Back" },   /* 戻る */
};

char s_japanese[TEXT_COUNT][64];   /* the Japanese in code page 932, each made when first asked for */
bool s_made[TEXT_COUNT];

} // namespace

const char* PortText(int text)
{
    if (text < 0 || text >= TEXT_COUNT) return "";
    const Text& t = s_texts[text];
    if (g_port.english && t.english) return t.english;
    if (!s_made[text]) {
        s_made[text] = true;
        if (!WideCharToMultiByte(932, 0, t.japanese, -1, s_japanese[text], sizeof(s_japanese[text]), 0, 0))
            lstrcpynA(s_japanese[text], t.english ? t.english : "?", sizeof(s_japanese[text]));
    }
    return s_japanese[text];
}
