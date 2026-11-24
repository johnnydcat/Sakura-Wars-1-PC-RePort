/* Stands in for the old iostream library (Visual C++ 6's <iostream.h> and <strstrea.h>, LIBCI.LIB), which no
   current compiler has. The game uses one thing of it: an istrstream over a text file's bytes, read a line at a
   time (TextFile, fileio.h). These are global classes, as the old library's were (fileio.h declares
   `class istream;`), and getline behaves as the old one did: a line longer than the buffer is cut without
   setting the failure bit (today's sets it, and every later read then fails). */
#ifndef PORT_COMPAT_IOSTREAM_H
#define PORT_COMPAT_IOSTREAM_H
#include <string.h>

class istream {
public:
    enum { eofbit = 1, failbit = 2 };
    istream(const char* data, int size) : m_at(data), m_end(data + size), m_state(0), m_count(0) {}
    operator void*() const { return (m_state & failbit) ? 0 : (void*)this; }
    int operator!() const { return m_state & failbit; }
    int eof() const { return m_state & eofbit; }
    int fail() const { return m_state & failbit; }
    int good() const { return m_state == 0; }
    int gcount() const { return m_count; }
    istream& getline(char* to, int limit, char delimiter = '\n')
    {
        int n = 0;
        m_count = 0;
        if (m_state) m_state |= failbit;   /* (the old ipfx: a stream that isn't good fails) */
        else if (limit--) {
            while (n < limit) {
                if (m_at == m_end) { m_state |= eofbit; if (!n) m_state |= failbit; break; }
                char c = *m_at;
                if (c == delimiter) { ++m_count; ++m_at; break; }
                if (to) to[n] = c;
                ++m_at;
                ++n;
            }
            m_count += n;
        }
        if (to && limit) to[n] = 0;
        return *this;
    }
private:
    const char* m_at;
    const char* m_end;
    int m_state;
    int m_count;
};

class istrstream : public istream {
public:
    /* (the old library's sizes: 0 is a string that ends at its zero, less than 0 has no end) */
    istrstream(char* data, int size = 0)
        : istream(data, size > 0 ? size : size == 0 ? (int)strlen(data) : 0x7fffffff - (int)data) {}
};

#endif
