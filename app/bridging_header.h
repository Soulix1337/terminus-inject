//
//  bridging_header.h
//  Terminus Inject - standalone on-device dylib injector
//

#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, InjectPhase) {
    InjectPhaseIdle          = 0,
    InjectPhaseKaslr         = 1,
    InjectPhaseExploit       = 2,
    InjectPhaseReady         = 3,
    InjectPhaseInjecting     = 4,
    InjectPhaseDone          = 5,
    InjectPhaseFailed        = 6,
};

// Exploit lifecycle
void ExploitInit(void (^ _Nullable progress)(InjectPhase phase));
void ExploitDeinit(void);
BOOL ExploitIsReady(void);

// Kernel info
uint64_t ExploitKernelBase(void);
uint64_t ExploitKernelSlide(void);

// Dylib injection
int InjectDylib(int pid, const char *path, void (^_Nullable progress)(NSString * _Nullable status));

// Process listing
NSArray<NSDictionary *> * _Nullable ListProcesses(void);

// Trustcache & AMFI helpers
int TrustcacheAddCDHash(const uint8_t *cdhash);
int AMFIPatchProcess(int pid);
