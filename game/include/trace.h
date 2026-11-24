/* The debug output (src/auto/text_0040FD60.cpp): DebugTraceN(format, ...) with N values after the format, as
 * wsprintf takes them ("SystemLoad Filename=%s\n"). The release build prints nothing (DebugOutput is empty), but the
 * calls and their strings are there. Every file may include this; a call passes the format as a const char*. */
#ifndef TRACE_H
#define TRACE_H

void DebugTrace0(const char* format, ...);
void DebugTrace1(const char* format, ...);
void DebugTrace2(const char* format, ...);
void DebugTrace3(const char* format, ...);
void DebugTrace4(const char* format, ...);

#endif
