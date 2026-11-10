#ifndef ESC_CODES_H
#define ESC_CODES_H

// terminal cursor manipulations

#define TC_SAVEPOS "\033[s"
#define TC_RESTOREPOS "\033[u"

#define TC_SHOWC "\033[?25h"
#define TC_HIDEC "\033[?25l"

#define TC_NEXTLN "\033[E"
#define TC_PREVLN "\033[F"

#define TC_COLUMN(n) "\033[" << n << "G"
#define TC_NEXTCOL "\033[C"
#define TC_PREVCOL "\033[D"

#define TC_ERRASE_AFTER_CURSOR "\033[0K"

// color manipulations

#define TC_CRESET "\033[0m"

#define TC_RED_BG "\033[41m"
#define TC_GREEN_BG "\033[42m"
#define TC_YELLOW_BG "\033[43m"
#define TC_BLUE_BG "\033[44m"
#define TC_MAGENTA_BG "\033[45m"
#define TC_DEFAULT_BG "\033[49m"

#define TC_RED_FG "\033[31m"
#define TC_GREEN_FG "\033[32m"
#define TC_YELLOW_FG "\033[33m"
#define TC_BLUE_FG "\033[34m"
#define TC_MAGENTA_FG "\033[35m"
#define TC_GRAY_FG "\033[90m"
#define TC_DEFAULT_FG "\033[39m"


#endif
