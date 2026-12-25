// readbuf.c -- a ring buffer between the disc and the code that splits a movie into its streams
#include "common.h"

/*
================
readBufCreate

Empties the buffer and sets its size.
================
*/
void readBufCreate(ReadBuf *b)
{
    b->put = b->count = 0;
    b->size = sizeof(b->data);
}

/*
================
readBufDelete

Nothing to do.
================
*/
void readBufDelete(ReadBuf *b)
{
}

/*
================
readBufBeginPut

Stores in ptr where the next data goes and returns the number of free bytes. The free part may go on at the
start of the buffer.
================
*/
int readBufBeginPut(ReadBuf *b, u_char **ptr)
{
    int size = b->size - b->count;

    if (size) {
        *ptr = b->data + b->put;
    }
    return size;
}

/*
================
readBufEndPut

Adds the size bytes that were just stored, or as many as there was room for. Returns that number.
================
*/
int readBufEndPut(ReadBuf *b, int size)
{
    int size_ok = MIN(b->size - b->count, size);

    b->put = (b->put + size_ok) % b->size;
    b->count += size_ok;
    return size_ok;
}

/*
================
readBufBeginGet

Stores in ptr where the oldest data is, when there is any, and returns the number of bytes in the buffer.
================
*/
int readBufBeginGet(ReadBuf *b, u_char **ptr)
{
    if (b->count) {
        *ptr = b->data + (b->put - b->count + b->size) % b->size;
    }
    return b->count;
}

/*
================
readBufEndGet

Takes size bytes off, or as many as there are. Returns that number.
================
*/
int readBufEndGet(ReadBuf *b, int size)
{
    int size_ok = MIN(b->count, size);

    b->count -= size_ok;
    return size_ok;
}
