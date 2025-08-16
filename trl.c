/* Timed readline function implementation using file descriptors and Select
 * function. Referenced: Dr. Jona Birch Author: Ansh Sharma
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

char *trl(int timeout) {
  static char buf[512];
  /*static buffer as this is a local variable meaning once the functon ends the
   * variable will be gone. but setting it as static means it'll be saved at the
   * global memory space and hene wil persist. this makes it easy to just return
   * a pointer and read values later instead of trying to copy the whole value
   * before the function ends. */

  struct timeval tv; // special time struct with seconds and microseconds needed
                     // by select system call
  int ret;

  tv.tv_sec = timeout;
  tv.tv_usec = 0;
  /*
   Timeout > 0 → blocks up to that many seconds.
    Timeout = 0 → “polling mode” → non-blocking check.
    Timeout = NULL → block forever until something happens.
  */

  fd_set rdfd;      // creates a set of filedescriptors
  FD_ZERO(&rdfd);   // zeros out the set so new filedescriptors can be added.
  FD_SET(0, &rdfd); // adds file descriptor 0 (stdin) to the set.

  ret = select(1, &rdfd, 0, 0, &tv);
  /* Select is a special system call that, instead of normal system calls like
   * read, doesn't block indefinetly. it takes input an fd number(highest fdnum
   * +1) for reference, an fd read set (set of fds to be polled for reading)
   * similarly fd write and error set (to be explored). and timeval struct for
   * timeout. it blocks the program only till, one of the fds in the given sets
   * are ready or timeval time has reached. if one of the fds are ready, it
   * returns a positive val and updates the set (rdfd) to only include the ready
   * fd. hence if a positive value is returned from select, we can say one of
   * the fd is ready and later check which one.
   * it works by telling the kernel to check the fd set while the program is
   * idle kernel just checks if each buffer is having some value (in case of
   * read) or space (in case of write) Once the kernel sees a buffer is ready to
   * be interacted with it tells the program. hence we can use the dame sys
   * calls as before (ex: read) to interact with the buffer but in this case the
   * program won't be blocked as the buffers already had data.*/

  if (ret && FD_ISSET(0, &rdfd)) {
    // fd_isset used to check if fd 0 still part of the rdfd set, i.e select
    // deemed it to be available for reading
    memset(buf, 0, 511);
    ret = read(0, buf, 511);
    if (ret < 1)
      return 0;
    ret--;
    buf[ret] = 0; // clear the last \n that came as user pressed enter to submit
                  // the line
    return buf;
  } else
    return 0;
}
int main() {
  int to = 5; // timeout
  char *name;

  printf("Kindly Enter your name:\n");
  name = trl(to);
  if (name)
    printf("Hello %s", name);
  else
    printf("Too Slow\n");
  return 0;
}
