// defs.h -- addresses for the DMA controller, and memory without the cache
//
// The debug info names this file and gives the lines of two functions that were compiled into others, but not their
// names. The names are those of WarJetz, whose movie player has the same two in a defs.h of its own.

#ifndef DEFS_H
#define DEFS_H

/*
================
DmaAddr

Returns an address as the DMA controller takes it
================
*/
static inline void *DmaAddr(void *val)
{
    return (void *) ((int) val & 0x0FFFFFFF);
}

/*
================
UncAddr

Returns the address where the same memory is reached without the cache
================
*/
static inline void *UncAddr(void *val)
{
    return (void *) (((int) val & 0x0FFFFFFF) | 0x20000000);
}

#endif
