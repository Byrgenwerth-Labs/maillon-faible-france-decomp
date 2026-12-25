// SS_MPEG.c -- the movie player: plays one file and returns when it is over. Three threads take turns: this
// one reads the file and splits it into picture and sound data, a second one decodes the pictures
// (videodec.c), and a third one does nothing but pass its turn on.

#include "common.h"
#include "../header/defs.h"

// registers of the DMA controller, with the names of Sony's manual
#define D_CTRL ((volatile u_int *) 0x1000E000)
#define D_STAT ((volatile u_int *) 0x1000E010)

static u_int movie(char *name);
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file);
static int isAudioOK(void);
static void initAll(char *bsfilename);
static void termAll(void);
static void defMain(void);

int isWithAudio = 1;
char *commandname = NULL;
char *VERSION = "1.2";
VoBuf voBuf;
static VoData voBufData[2];
static VoTag voBufTag[2];
static u_long128 viBufTag[257];
static u_char mpegWork[1868288];
static char defStack[2048];
ReadBuf readBuf;
static u_char audioBuff[49152];
static u_long128 viBufData[32768];
static char videoDecStack[16384];
static TimeStamp timeStamp[512];
int videoDecTh;
int defaultTh;
StrFile infile;
VideoDec videoDec;
AudioDec audioDec;
int frd;
sceGsDBuff db;

/*
================
SS_PlayMPEG

Plays the movie name, a path on the disc, and returns when it is over. Stops all sounds before and sets the
sound up again after. Always returns 0.
================
*/
int SS_PlayMPEG(char *name)
{
    u_int i;
    char filename[100];

    printf("In Start MPEG!\n");
    while (VU1_DmaGetStatus()) {
    }
    sceGsSyncPath(0, 0);
    printf("start of mpeg\n");

    for (i = 0; i < 48; i++) {
        SS_StopChannel(i);
    }
    for (i = 0; i < 4; i++) {
        SOUND_CloseStreamBuffer(i);
    }
    FlushIOPCommand(0);
    for (i = 0; i < 48; i++) {
        SS_StopChannel(i);
    }
    FlushIOPCommand(0);

    sceSifInitIopHeap();
    FlushCache(0);

    clearGsMem(0, 0, 0, 640, 512);
    sceGsSetDefDBuff(&db, 0, 670, 256, 0, 0, 1);
    FlushCache(0);

    printf("about to enter movie playing\n");

    strcpy(filename, "host0:");
    strcpy(filename, "cdrom0:\\");
    printf("file name = %s\n", filename);
    strcat(filename, name);
    printf("filename 2 = %s\n", filename);
    strcat(filename, ";1");
    printf("filename 3 = %s\n", filename);

    while (movie(filename) != 1) {
    }

    printf("MOVIE TERMINATED\n");
    sceSifInitIopHeap();
    sceGsSyncPath(0, 0);
    clearGsMem(0, 0, 0, 640, 512);
    SS_ReInitSound();

    return 0;
}

/*
================
movie

Plays one file. Always returns 1.
================
*/
static u_int movie(char *name)
{
    printf("========================== decode MPEG2 ==============================\n");

    initAll(name);
    readMpeg(&videoDec, &readBuf, &infile);

    printf("Terminating resources\n");
    termAll();
    printf("Terminated resources\n");

    return 1;
}

/*
================
readMpeg

Reads the file and plays it to its end, or until a button stops it. Always returns 1.

SS_MPEG_Quit is recorded, in $v1. It is set to 1 where the original loads that register, and never read.
Without the 0 at its start the compiler drops it.
================
*/
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file)
{
    u_char *put_ptr;
    u_char *get_ptr;
    int putsize;
    int getsize;
    int readrest = file->size;
    int writerest = file->size;
    int count;
    int proceed;
    int isStarted = 0;
    short SS_MPEG_Quit = 0;
    int isPaused = 0;    // never set
    int Min_TimeOut = 5000;    // turns of the loop before a button can stop the movie

    while (isPaused || (writerest > 4 && videoDecGetState(vd) != 3)) {
        Min_TimeOut = Min_TimeOut > 0 ? Min_TimeOut - 1 : 0;

        // a button on the second controller makes it the first one, and TempPad keeps the other
        if (pad0 == pad1) {
            pad0 = TempPad;
        }

        NuPs2ReadPad(pad0);
        NuPs2ReadPad(pad1);

        if (pad1->paddata_db) {
            TempPad = pad0;
            pad0 = pad1;
        }

        // the start button stops the movie. In the demo the others do as well, but not the directions and the sticks
        if (Min_TimeOut <= 0 && ((pad0->paddata_db & 0x800)
                || (demo_mode == 1 && ((pad0->paddata_db & 0x10) || (pad0->paddata_db & 0x80) || (pad0->paddata_db & 0x20)
                || (pad0->paddata_db & 0x40) || (pad0->paddata_db & 0x100) || (pad0->paddata_db & 8)
                || (pad0->paddata_db & 2) || (pad0->paddata_db & 4) || (pad0->paddata_db & 1))))) {
            SS_MPEG_Quit = 1;
            if (pad1->paddata_db) {
                pad0 = TempPad;
            }
            if (demo_mode == 1) {
                exit_of_demo = 1;
            }
            videoDecAbort(&videoDec);
        }

        // read the next 64 KB
        putsize = readBufBeginPut(rb, &put_ptr);
        if (readrest > 0 && putsize >= 0x10000) {
            count = strFileRead(file, put_ptr, 0x10000);
            readBufEndPut(rb, count);
            readrest -= count;
        }

        switchThread();

        // split what is there; the library calls videoCallback and pcmCallback
        getsize = readBufBeginGet(rb, &get_ptr);
        if (getsize > 0) {
            proceed = sceMpegDemuxPssRing(&vd->mpeg, get_ptr, getsize, rb->data, rb->size);
            readBufEndGet(rb, proceed);
            writerest -= proceed;
        }

        proceedAudio();

        // begin once the buffers are full
        if (isStarted == 0 && voBufIsFull(&voBuf) && isAudioOK()) {
            startDisplay(1);
            if (isWithAudio) {
                audioDecStart(&audioDec);
            }
            isStarted = 1;
        }
    }

    // let the rest play
    while (!videoDecFlush(vd)) {
        switchThread();
    }
    while (!videoDecIsFlushed(vd) && videoDecGetState(vd) != 3) {
        switchThread();
    }

    endDisplay();
    if (isWithAudio) {
        audioDecReset(&audioDec);
    }

    ideal_alpha = 0;
    return 1;
}

/*
================
switchThread

Lets the next thread have its turn.
================
*/
void switchThread(void)
{
    RotateThreadReadyQueue(1);
}

/*
================
isAudioOK

Tells whether the sound can start. A movie without sound always can.
================
*/
static int isAudioOK(void)
{
    return isWithAudio ? audioDecIsPreset(&audioDec) : 1;
}

/*
================
initAll

Sets the buffers, threads and interrupt handlers up and opens the file, trying until that works.
================
*/
static void initAll(char *bsfilename)
{
    struct ThreadParam th_param;

    *D_CTRL |= 3;    // turns the DMA controller on
    *D_STAT = 4;     // clears the interrupt flag of channel 2, which goes to the graphics chip

    readBufCreate(&readBuf);
    printf("mpeg init\n");

    sceMpegInit();
    videoDecCreate(&videoDec, mpegWork, sizeof(mpegWork), viBufData, viBufTag, 256, timeStamp, 512);

    printf("Audio init\n");
    sceSdRemoteInit();
    audioDecCreate(&audioDec, audioBuff, sizeof(audioBuff), 0x6000);

    printf("vid to be played\n");
    videoDecSetStream(&videoDec, sceMpegStrM2V, 0, videoCallback, &readBuf);
    if (isWithAudio) {
        videoDecSetStream(&videoDec, sceMpegStrPCM, 0, pcmCallback, &readBuf);
    }

    voBufCreate(&voBuf, UncAddr(voBufData), voBufTag, 2);

    th_param.entry = defMain;
    th_param.stack = defStack;
    th_param.stackSize = sizeof(defStack);
    th_param.initPriority = 1;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    defaultTh = CreateThread(&th_param);
    StartThread(defaultTh, NULL);

    th_param.entry = videoDecMain;
    th_param.stack = videoDecStack;
    th_param.stackSize = sizeof(videoDecStack);
    th_param.initPriority = 1;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    videoDecTh = CreateThread(&th_param);
    StartThread(videoDecTh, &videoDec);

    while (!strFileOpen(&infile, bsfilename)) {
        printf("Can't Open file %s\n", bsfilename);
    }

    videoDec.hid_vblank = AddIntcHandler(2, vblankHandler, 0);
    EnableIntc(2);

    videoDec.hid_endimage = AddDmacHandler(2, handler_endimage, 0);
    EnableDmac(2);
}

/*
================
termAll

Undoes initAll.
================
*/
static void termAll(void)
{
    readBufDelete(&readBuf);
    voBufDelete(&voBuf);

    TerminateThread(videoDecTh);
    DeleteThread(videoDecTh);

    TerminateThread(defaultTh);
    DeleteThread(defaultTh);

    DisableDmac(2);
    RemoveDmacHandler(2, videoDec.hid_endimage);

    DisableIntc(2);
    RemoveIntcHandler(2, videoDec.hid_vblank);

    videoDecDelete(&videoDec);
    audioDecDelete(&audioDec);

    strFileClose(&infile);
}

/*
================
defMain

The thread that only passes its turn on.
================
*/
static void defMain(void)
{
    while (1) {
        switchThread();
    }
}

/*
================
ErrMessage

Prints an error message.
================
*/
void ErrMessage(char *message)
{
    printf("[ Error ] %s\n", message);
}

/*
================
proceedAudio

Sends sound data on to the sound hardware.
================
*/
void proceedAudio(void)
{
    audioDecSendToIOP(&audioDec);
}
