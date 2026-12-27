//
//  bridging_header.h
//  Terminus Inject - standalone on-device dylib injector
//

typedef enum : int {
    InjectPhaseKaslr = 0,
    InjectPhaseTransport,
    InjectPhaseCarrier,
    InjectPhaseReady,
    InjectPhaseFailed
} InjectPhase;

// Exploit lifecycle
int  ExploitInit(void (^ _Nullable progress)(InjectPhase phase, NSString * _Nullable status));
void ExploitDeinit(void);
int  ExploitIsReady(void);

// Kernel info
uint64_t ExploitKernelBase(void);
uint64_t ExploitKernelSlide(void);

// Dylib injection
// path  = on-device path, e.g. "/var/jb/usr/lib/my.dylib"
// pid   = target process id (0 = kernel task)
// returns 0 on success
int InjectDylib(const char *path, int pid);

// Process listing (returns JSON-encoded array via out param)
int ListProcesses(char **outJson);

// Trustcache & AMFI helpers
int TrustcacheAddCDHash(const uint8_t *cdhash, size_t len);
int AMFIPatchProcess(int pid);
