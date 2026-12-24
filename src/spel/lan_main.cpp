// lan_main.cpp: the game's texts in one language. The file is named by its __FILE__.

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// GLOBAL: SPEL 0x4dcc58
extern int text_count;

// The names are ours.
// FUNCTION: SPEL 0x431d30
int check_text(int index)
{
    if (index < 0 || index >= text_count)
        fatal_error("%s (%d) Text index incorrect! \nIndex :%d, texts read: %d", "C:\\work\\A2racII\\Game\\lan_main.cpp", 42, index, text_count);
    return index;
}
