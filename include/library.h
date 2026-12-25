// library.h -- the library functions the game calls: C library, Sony's libraries
//
// Written by hand: the debug info has no prototypes for them, and no SDK header was at hand. They are written down from
// knowledge of the libraries' public interfaces, with the types of types.h. What a matching call confirms is the number of
// parameters and which are int, 64-bit, float or pointer; not const, not signedness, not what a pointer points to.
// Add a function here when a new one turns up.

#ifndef HH_LIBRARY_H
#define HH_LIBRARY_H

#include "types.h"

// C library
int printf(const char *format, ...);
int sprintf(char *buf, const char *format, ...);
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
int memcmp(const void *a, const void *b, size_t n);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, size_t n);
char *strcat(char *dst, const char *src);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
int strcasecmp(const char *a, const char *b);
int strncasecmp(const char *a, const char *b, size_t n);
size_t strlen(const char *s);
char *strstr(const char *s, const char *find);
char *index(const char *s, int c);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
char *strupr(char *s);
char *strlwr(char *s);
int atoi(const char *s);
void qsort(void *base, size_t n, size_t size, int (*compare)(const void *, const void *));
void *malloc(size_t size);
void *memalign(size_t alignment, size_t size);
void free(void *p);
int abs(int x);
int rand(void);
void srand(unsigned int seed);
extern const char _ctype_[];    // a class for each character: 1 upper case, 2 lower case, 4 digit
#define islower(c) ((_ctype_ + 1)[(unsigned int) (c)] & 2)
#define isalnum(c) ((_ctype_ + 1)[(unsigned int) (c)] & 7)
#define toupper(c) ({ int __x = (c); islower(__x) ? __x - 'a' + 'A' : __x; })
void exit(int status);
double sin(double x);
double cos(double x);
double tan(double x);
double sqrt(double x);
double floor(double x);
double ceil(double x);
float sinf(float x);
float cosf(float x);
float tanf(float x);
float sqrtf(float x);
float atan2f(float y, float x);

// Sony kernel
int AddIntcHandler(int cause, int (*handler)(), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddDmacHandler(int channel, int (*handler)(), int next);
int RemoveDmacHandler(int channel, int id);
int EnableDmac(int channel);
int DisableDmac(int channel);
int DIntr(void);
int EIntr(void);
int CreateSema(struct SemaParam *param);
int DeleteSema(int id);
int SignalSema(int id);
int WaitSema(int id);
int CreateThread(struct ThreadParam *param);
int DeleteThread(int id);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int ChangeThreadPriority(int id, int priority);
int RotateThreadReadyQueue(int priority);
int GetThreadId(void);
int SleepThread(void);
int WakeupThread(int id);
int iWakeupThread(int id);
int SuspendThread(int id);
int iSuspendThread(int id);
int ResumeThread(int id);
extern int _gp;    // set by the linker; its address is a thread's $gp
extern int _end;    // set by the linker; its address is the end of the program
// the end of an interrupt handler: waits for its writes and allows interrupts again
#define ExitHandler() __asm__ volatile("sync.l; ei")
// interrupts off, tried again until the status register shows it, and on. Macros of ours: the original has these instructions
// in the middle of its functions, and stat is recorded as a variable of theirs
// Four statements, not one: the compiler lengthens a loop of fewer than five operations with nops, and the original's has none
#define DI() { \
    u_int stat; \
    do { \
        __asm__ volatile("di"); \
        __asm__ volatile("sync.p"); \
        __asm__ volatile("mfc0 %0, $12" : "=r" (stat)); \
        __asm__ volatile("nop"); \
    } while (stat & 0x10000); \
}
#define EI() __asm__ volatile("ei")
void FlushCache(int operation);

// Sony files, IOP and RPC
int sceOpen(const char *name, int flags, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, const void *buf, int size);
int sceLseek(int fd, int offset, int where);
int sceFsReset(void);
void sceSifInitRpc(unsigned int mode);
unsigned int sceSifSetDma(sceSifDmaData *data, int n);
int sceSifDmaStat(unsigned int id);
unsigned int sceSifSendCmd(unsigned int command, void *packet, int size, void *from, void *to, int length);
int sceSifGetSreg(int number);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceSifInitIopHeap(void);
void *sceSifAllocIopHeap(unsigned int size);
int sceSifFreeIopHeap(void *addr);
int sceSifLoadFileReset(void);
int sceSifLoadModule(const char *name, int args, const char *argp);

// Sony disc
int sceCdInit(int mode);
int sceCdInitEeCB(int priority, void *stack, int size);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
int sceCdGetDiskType(void);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode);
int sceCdSeek(unsigned int lbn);
int sceCdSync(int mode);
int sceCdReadClock(sceCdCLOCK *clock);
void *sceCdCallback(void (*function)());
int sceCdStInit(unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr);
int sceCdStStart(unsigned int lbn, sceCdRMode *mode);
int sceCdStStop(void);
int sceCdStRead(unsigned int sectors, unsigned int *buf, unsigned int mode, unsigned int *err);

// Sony graphics and DMA
// guess: the parameters' names
int sceDevFont(u_long128 *packet, int x, int y, int z, const char *text, int mode);
// the registers of timer 0, by their names in Sony's EE manual. The game lets it count the lines of the screen
#define T0_COUNT ((volatile u_int *) 0x10000000)
#define T0_MODE ((volatile u_int *) 0x10000010)
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsResetPath(void);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuff(sceGsDBuff *dp, int id);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsPutDrawEnv(sceGifTag *giftag);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
int sceGsPutDispEnv(sceGsDispEnv *disp);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr);
int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr);
sceDmaChan *sceDmaGetChan(int id);
int sceDmaReset(int mode);
void sceDmaSend(sceDmaChan *d, void *tag);
void sceDmaSendN(sceDmaChan *d, void *addr, int size);
void sceGifPkInit(sceGifPacket *packet, u_long128 *base);
void sceGifPkReset(sceGifPacket *packet);
void sceGifPkTerminate(sceGifPacket *packet);
unsigned int sceGifPkSize(sceGifPacket *packet);
void sceGifPkAddGsData(sceGifPacket *packet, unsigned long data);
void sceGifPkAddGsAD(sceGifPacket *packet, unsigned int address, unsigned long data);
void sceGifPkOpenGifTag(sceGifPacket *packet, u_long128 giftag);
void sceGifPkCloseGifTag(sceGifPacket *packet);
void sceGifPkCnt(sceGifPacket *packet, unsigned int word0, unsigned int word1, unsigned int flag);
void sceGifPkEnd(sceGifPacket *packet, unsigned int word0, unsigned int word1, unsigned int flag);
void sceGifPkRef(sceGifPacket *packet, u_long128 *addr, unsigned int size, unsigned int word0, unsigned int word1, unsigned int flag);
unsigned int *sceGifPkReserve(sceGifPacket *packet, unsigned int n);
int sceDevVif0Reset(void);
int sceDevVif1Reset(void);
int sceDevVu0Reset(void);
int sceDevVu1Reset(void);

// Sony vectors and matrices
void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
void sceVu0ClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float min, float max);
void sceVu0FTOI0Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1);
void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1);
void sceVu0MulVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);
void sceVu0UnitMatrix(sceVu0FMATRIX m);
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot);
void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv);
void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1, int mode);
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2);
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a);
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);

// Sony memory card
int sceMcInit(void);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcChdir(int port, int slot, const char *name, char *pwd);
int sceMcDelete(int port, int slot, const char *name);
int sceMcFormat(int port, int slot);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);

// Sony movies
int sceMpegInit(void);
int sceMpegCreate(sceMpeg *mp, u_char *work, int size);
int sceMpegDelete(sceMpeg *mp);
int sceMpegReset(sceMpeg *mp);
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
int sceMpegGetPicture(sceMpeg *mp, sceIpuRGB32 *rgb32, int mbcount);
int sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb);
int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *top, int ring_size);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type, sceMpegCallback callback, void *anyData);
sceMpegCallback sceMpegAddStrCallback(sceMpeg *mp, sceMpegStrType type, int ch, sceMpegCallback callback, void *anyData);

// Sony pads, sound and fonts
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, u_long128 *addr);
int scePadRead(int port, int slot, unsigned char *rdata);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int sceMtapInit(void);
int sceMtapPortOpen(int port);
int sceMtapGetConnection(int port);
int sceSdRemoteInit(void);
int sceSdRemote(int mode, ...);

// Macros of ours, for expressions that repeat so exactly that there must have been one. The names aren't recorded. MIN and MAX compare with
// <= and >=: drafts use these forms, and a matching function is what confirms one
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) >= (b) ? (a) : (b))
#define SIGN(x) ((x) < 0 ? -1 : (x) > 0 ? 1 : 0)
#define ABS(x) ((x) > 0 ? (x) : -(x))
#define DEG2RAD(x) ((x) * 3.1415927f / 180.0f)
#define RAD2DEG(x) ((x) * 180.0f / 3.1415927f)

// Sony: printing, remote calls, drawing hardware, movies, packets
void scePrintf(const char *format, ...);
int sceSifBindRpc(sceSifClientData *client, unsigned int id, unsigned int mode);
int sceSifCallRpc(sceSifClientData *client, unsigned int function, unsigned int mode, void *send, int ssize, void *receive, int rsize, sceSifEndFunc end, void *end_param);
int sceSifCheckStatRpc(sceSifClientData *client);
sceSifQueueData *sceSifSetRpcQueue(sceSifQueueData *queue, int key);
void sceSifRegisterRpc(sceSifServeData *serve, unsigned int id, sceSifRpcFunc function, void *buf, sceSifRpcFunc cancel, void *cancel_buf, sceSifQueueData *queue);
sceSifServeData *sceSifGetNextRequest(sceSifQueueData *queue);
void sceSifExecRequest(sceSifServeData *serve);
int sceCdTrayReq(int param, unsigned int *changed);
int sceMcUnformat(int port, int slot);
int sceDmaSync(sceDmaChan *d, int mode, int timeout);
void sceDevVu1PutDBit(int value);
void sceGsSetDefDBuffDc(sceGsDBuffDc *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuffDc(sceGsDBuffDc *dp, int id);
int sceGsSetDefTexEnv(sceGsTexEnv *tex, int flush, short tbp0, short tbw, short psm, short w, short h, short tfx, short cbp, short cpsm, short cld, short filter);
int sceIpuInit(void);
void sceIpuStopDMA(sceIpuDmaEnv *env);
void sceIpuRestartDMA(sceIpuDmaEnv *env);
int sceIpuSync(int mode, unsigned short timeout);
void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd);
void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);
void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);
void sceGifPkAddGsDataN(sceGifPacket *packet, unsigned long *data, unsigned int n);
void sceVif1PkInit(sceVif1Packet *packet, u_long128 *base);
void sceVif1PkReset(sceVif1Packet *packet);
void sceVif1PkTerminate(sceVif1Packet *packet);
void sceVif1PkCnt(sceVif1Packet *packet, unsigned int flag);
void sceVif1PkEnd(sceVif1Packet *packet, unsigned int flag);
void sceVif1PkRef(sceVif1Packet *packet, void *data, unsigned int n, unsigned int code1, unsigned int code2, unsigned int flag);
void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
void sceVif1PkAddDataN(sceVif1Packet *packet, unsigned int *data, unsigned int n);
void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flag);
void sceVif1PkCloseDirectCode(sceVif1Packet *packet);
void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned int address, unsigned int command, unsigned int cl, unsigned int wl);
void sceVif1PkCloseUpkCode(sceVif1Packet *packet);
void sceVif1PkAddUpkData32(sceVif1Packet *packet, unsigned int data);
void sceVif1PkAddUpkData64(sceVif1Packet *packet, unsigned long data);
void sceVif1PkAddUpkData128(sceVif1Packet *packet, u_long128 data);
void sceVif1PkAddUpkData32N(sceVif1Packet *packet, unsigned int *data, unsigned int n);
void sceVif1PkAddUpkData128N(sceVif1Packet *packet, u_long128 *data, unsigned int n);

// ---------------------------------------------------------------- nu2, Traveller's Tales' own library
//
// The debug info has its types and the names of its functions, but no prototypes. These follow from the calls: which registers each argument
// goes through, and what becomes of the result. The names of the parameters are guesses, and so is what a pointer points to where no type says it.

// Reports an error: NuErrorProlog notes the place and returns the function that prints the message. nu2 had a macro for the first call. Its name isn't
// recorded; ours is NU_ERROR. The file and the line are numbers and texts of the original's code, so __FILE__ and __LINE__ can't be used.
typedef void NuErrorFn(char *format, ...);
NuErrorFn *NuErrorProlog(char *file, int line);
#define NU_ERROR(file, line) NuErrorProlog(file, line)
void *NuMemAllocFn(int size, char *file, int line);
void NuMemFreeFn(void *p, char *file, int line);

extern NUMTX numtx_identity;
extern float NuTrigTable[65536];    // the sine; a whole circle is 65536
void NuTrigInit(void);
int NuAtan2D(float dy, float dx);
float NuRandFloat(void);
void NuMtxSetScale(NUMTX *m, NUVEC *scale);
void NuMtxTranslate(NUMTX *m, NUVEC *t);
void NuMtxRotateX(NUMTX *m, int angle);
void NuMtxRotateY(NUMTX *m, int angle);
void NuMtxRotateZ(NUMTX *m, int angle);

// files
void NuFileInit(int device);
int NuFileSize(char *name);
int NuFileLoadBuffer(char *name, void *buffer, int size);
NUFILE NuFileOpen(char *name, NUFILEMODE mode);
int NuFileSeek(NUFILE file, int offset, NUFILESEEK from);
int NuFileRead(NUFILE file, void *buffer, int size);
void NuFileClose(NUFILE file);

// the machine
void NuPs2Init(void);
void NuPs2InitIOP(void);
void NuPs2InitVU(void);
void NuPs2InitVideo(int w, int h, int x, int y, int mode);
void NuPs2VideoSetPos(int x, int y);
NUPAD *NuPs2OpenPad(int port, int slot);
void NuPs2ReadPad(NUPAD *pad);
void InitSkinning(int size);
void ResetSkinning(void);
int VU1_DmaGetStatus(void);

// textures, materials, cameras and lights
void NuTexInit(void);
int NuTexCreate(NUTEX *tex);
NUTEX *NuTexReadBitmap(char *name);
void NuTexDestroy(int tid);
void NuMtlInit(void);
NUMTL *NuMtlCreate(int count);
void NuMtlUpdate(NUMTL *mtl);
void NuMtlDestroy(NUMTL *mtl);
void NuVpInit(void);
NUCAMERA *NuCameraCreate(void);
void NuCameraSet(NUCAMERA *camera);
void NuLightInit(void);

// objects, scenes and animations
void NuGobjInit(void);
NUGSCENE *NuGScnRead(VARIPTR *buffer, VARIPTR end, char *name);
void NuGScnRndr(NUGSCENE *scene);
void NuGScnRndr2(NUGSCENE *scene, float alpha);
NUHGOBJ *NuHGobjLoad(char *name);
void NuHGobjDestroy(NUHGOBJ *object);
void NuHGobjEval(NUHGOBJ *object, int n, void *joints, NUMTX *matrices);
void NuHGobjEvalAnim(NUHGOBJ *object, NUANIMDATA *animation, float time, int n, void *joints, NUMTX *matrices);
int NuHGobjRndrMtxDwa(NUHGOBJ *object, NUMTX *place, int n, short *layers, NUMTX *matrices, float **blend);
NUANIMDATA *NuAnimDataLoad(char *name);
void NuAnimDataDestroy(NUANIMDATA *animation);

// drawing
void NuRndrInitEx(int size);
int NuRndrBeginScene(int target);
void NuRndrEndScene(void);
void NuRndrSwapScreen(int wait);
void NuRndrSwapStreamBuffers(void);
void NuRndrGradClear(int flags, unsigned int top, unsigned int bottom, float depth);
void NuRndrSetAmbientLight(NUVEC *colour);
void NuRndrTri3dClip(NUVTX_TC1 *vertices, int count, int flags, NUMTL *mtl);
void NuRndrSetDirectionalLights(NUVEC *dir0, NUCOLOUR3 *colour0, NUVEC *dir1, NUCOLOUR3 *colour1, NUVEC *dir2, NUCOLOUR3 *colour2);
void NuRndrRect2di(int x, int y, int w, int h, int colour, NUMTL *mtl);
void NuRndrRectUV2di(int x, int y, int w, int h, float u0, float v0, float u1, float v1, int colour, NUMTL *mtl);
void NuFntScale(int w, int h);
void NuFntMoveAbs(int x, int y);
void NuFntPrint(char *format, ...);
int VSync(void);

// wait until the writes to memory are done. A macro of ours, for an instruction that C can't give
#define SYNC() __asm__ volatile("sync.l")

// The compiler's stdarg.h: each argument takes 8 bytes
#define va_arg(ap, type) (*(type *) ((ap += 8) - 8))

#endif
