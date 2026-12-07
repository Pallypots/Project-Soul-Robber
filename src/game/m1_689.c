/* Area m1, file 689: whole-file loader (0x000373A0). Names inferred. */
#include <stdint.h>

extern char r1e_strOpenErr2615AC[];            /* "OPEN ERR LOOP %s\n" */
void *sub_00051560(const char *name);           /* cached copy, if any */
int   sub_00051850(const char *name);           /* cached size, 0 if none */
void *sub_00053AB0(int size, const char *tag, int line);
void  sub_0004F580(const char *name, void *buf);
void  r1e_MovieRun(void);                        /* 0x0004F4E0 */
int   r4b_FileOpen(const char *name, int mode, int perm);
void  sub_000586E0(int a);
int   sub_001C8036(const char *fmt, ...);
int   r4b_FileReadAsync(int fd, void *buf, int size);
/* returns the new position (the last call's result); regargs fd=EBX off=EDI whence=ESI */
int   r1e_SeekRetry(int fd, int off, int whence);
int   r1e_CloseRetry(int fd);                    /* regargs fd=ESI */

/* 0x000373A0: load size bytes of file name from offset ofs into buf
   (allocated when 0; size 0 = to the end of the file). Files already in the
   cache come from there. Returns the buffer, or 0 when the file cannot be
   opened or no memory is left. */
void *m1_FileLoad0373A0(const char *name, int ofs, int size, void *buf)
{
    void *p;
    int n, fd, r;

    if ((p = sub_00051560(name)) != 0)
        return p;
    n = sub_00051850(name);
    if (n > 0) {
        if (buf != 0 || (buf = sub_00053AB0(n, 0, 0x180)) != 0) {
            sub_0004F580(name, buf);
            r1e_MovieRun();
            return buf;
        }
    }
    fd = r4b_FileOpen(name, 1, 0x1FF);
    if (fd < 0) {
        sub_000586E0(0);
        sub_001C8036(r1e_strOpenErr2615AC, name);
        return 0;
    }
    if (size == 0) {
        size = r1e_SeekRetry(fd, 0, 2) - ofs;
        goto seek;
    }
    if (ofs != 0) {
seek:
        r1e_SeekRetry(fd, ofs, 0);
    }
    if (buf == 0) {
        buf = sub_00053AB0(size, name, 0x19D);
        if (buf == 0) {
            r1e_CloseRetry(fd);
            return 0;
        }
    }
    if (size != -1) {
        for (;;) {
            r = r4b_FileReadAsync(fd, buf, size);
            if (r < 0) {
                sub_000586E0(0);
                continue;
            }
            if (r == size)
                break;
        }
    }
    r1e_CloseRetry(fd);
    return buf;
}
