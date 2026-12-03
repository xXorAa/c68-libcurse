#include <string.h>
#include "curses.h"
#include "window.h"

/*AT&T
AT&T This routine, for positive n, inserts n lines into the specified
AT&T window above the current line.  The bottom n lines are lost.
AT&T For negative n, deletes n lines (starting with the one under the
AT&T cursor), and move the remaining lines up,  The bottom n lines are
AT&T cleared.  The current cursor position remains the same.
AT&T */

int
winsdelln(WINDOW *win, int n)
{
  int first, end, count, row, col, blank_start, blank_end;
  chtype blank;
  size_t size;

  if(win == 0) return(ERR);
  if(n == 0) return(OK);

  first = win->_cury;
  end = win->_rows;
  count = end - first;
  size = win->_cols * sizeof(chtype);

  if(n > 0)
    {
    if(n < count) count = n;
    /* Copy down from the bottom so unread rows stay intact. */
    for(row = end - 1; row >= first + count; row--)
      (void)memcpy(win->_lines[row].line, win->_lines[row - count].line, size);
    blank_start = first;
    blank_end = first + count;
    }
  else
    {
    if(n > -count) count = -n;
    /* Copy up from the cursor so unread rows stay intact. */
    for(row = first; row < end - count; row++)
      (void)memcpy(win->_lines[row].line, win->_lines[row + count].line, size);
    blank_start = end - count;
    blank_end = end;
    }

  blank = ' ' | (win->_attr & A_ATTRIBUTES);
  for(row = blank_start; row < blank_end; row++)
    for(col = 0; col < win->_cols; col++)
      win->_lines[row].line[col] = blank;

  win->_flags |= F_INSERTED;
  return(touchline(win, first, end - first));
}
