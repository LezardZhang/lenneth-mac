#import <Cocoa/Cocoa.h>
#import <WebKit/WebKit.h>
@interface GuidePanel : NSObject<WKNavigationDelegate>
@property(strong) NSPanel *panel;
@property(strong) WKWebView *web;
@property(strong) NSPanel *reader;
@property(strong) WKWebView *site;
@end
@implementation GuidePanel
- (void)showMap:(NSURL *)url {
    if(!self.reader){
        NSRect screen=self.panel.screen.visibleFrame;
        CGFloat width=MIN(880,NSWidth(screen)*0.58);
        NSPanel *p=[[NSPanel alloc] initWithContentRect:NSMakeRect(NSMinX(screen),NSMinY(screen)+40,width,NSHeight(screen)-110) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO];
        self.reader=p;p.title=@"青珠の星々 · 在线图文　触控板双指缩放";
        p.hidesOnDeactivate=NO;p.releasedWhenClosed=NO;p.level=NSFloatingWindowLevel;
        p.collectionBehavior=NSWindowCollectionBehaviorFullScreenAuxiliary;
        WKWebViewConfiguration *cfg=[WKWebViewConfiguration new];cfg.websiteDataStore=WKWebsiteDataStore.nonPersistentDataStore;
        cfg.defaultWebpagePreferences.allowsContentJavaScript=NO;
        self.site=[[WKWebView alloc] initWithFrame:p.contentView.bounds configuration:cfg];
        self.site.allowsMagnification=YES;self.site.navigationDelegate=self;p.contentView=self.site;
        if(NSWidth(screen)-width>360){
            NSRect f=self.panel.frame;f.size.width=MIN(f.size.width,NSWidth(screen)-width-10);
            f.origin.x=NSMaxX(screen)-NSWidth(f);[self.panel setFrame:f display:YES];
        }
        [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(closeMap:) name:NSWindowWillCloseNotification object:self.panel];
    }
    [self.site loadRequest:[NSURLRequest requestWithURL:url]];
    [self.reader makeKeyAndOrderFront:nil];
}
-(void)closeMap:(NSNotification*)n{[self.reader close];}

- (void)show {
    if (!self.panel) {
        NSPanel *p=[[NSPanel alloc] initWithContentRect:NSMakeRect(0,0,520,720) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO];
        self.panel=p;
        p.title=@"北欧女神 · 英灵手册";
        p.hidesOnDeactivate=NO;
        p.releasedWhenClosed=NO;
        p.collectionBehavior=NSWindowCollectionBehaviorFullScreenAuxiliary;
        p.level=NSFloatingWindowLevel;
        p.minSize=NSMakeSize(340,360);
        [p center];
        [p setFrameAutosaveName:@"VPGuideWindow"];
        WKWebView *w=[[WKWebView alloc] initWithFrame:p.contentView.bounds];
        self.web=w;w.navigationDelegate=self;
        p.contentView=w;
        NSURL *url=[NSBundle.mainBundle URLForResource:@"guide" withExtension:@"html"];
        if(url)[w loadFileURL:url allowingReadAccessToURL:url.URLByDeletingLastPathComponent];
    }
    [self.panel makeKeyAndOrderFront:nil];
}
- (void)webView:(WKWebView *)view decidePolicyForNavigationAction:(WKNavigationAction *)action decisionHandler:(void (^)(WKNavigationActionPolicy))reply {
    NSURL *url=action.request.URL;
    if([url.scheme isEqual:@"https"] && [url.host isEqual:@"www.seiju.info"]){
        if(view==self.site){reply(WKNavigationActionPolicyAllow);return;}
        reply(WKNavigationActionPolicyCancel);[self showMap:url];return;
    }
    if(view==self.web && url.isFileURL){reply(WKNavigationActionPolicyAllow);return;}
    if(action.navigationType==WKNavigationTypeLinkActivated && [url.scheme isEqual:@"https"])[NSWorkspace.sharedWorkspace openURL:url];
    reply(WKNavigationActionPolicyCancel);
}
@end
void VPGuideShow(void){
    static GuidePanel *guide;
    if(!guide)guide=[GuidePanel new];
    [guide show];
}
#ifdef GUIDE_STANDALONE
@interface GuideApp : NSObject<NSApplicationDelegate>
@end
@implementation GuideApp
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender{return YES;}
- (void)applicationDidFinishLaunching:(NSNotification *)n{
    NSMenu *bar=[NSMenu new], *menu=[NSMenu new];
    NSMenuItem *root=[NSMenuItem new];[bar addItem:root];root.submenu=menu;
    [menu addItemWithTitle:@"退出手册" action:@selector(terminate:) keyEquivalent:@"q"];
    NSMenu *edit=[[NSMenu alloc] initWithTitle:@"编辑"];
    NSMenuItem *ed=[NSMenuItem new];[bar addItem:ed];ed.submenu=edit;
    [edit addItemWithTitle:@"复制" action:@selector(copy:) keyEquivalent:@"c"];
    [edit addItemWithTitle:@"粘贴" action:@selector(paste:) keyEquivalent:@"v"];
    [edit addItemWithTitle:@"全选" action:@selector(selectAll:) keyEquivalent:@"a"];
    NSApp.mainMenu=bar;
    VPGuideShow();[NSApp activate];
}
@end
int main(void){@autoreleasepool{
    NSApplication *app=NSApplication.sharedApplication;
    __attribute__((objc_precise_lifetime)) GuideApp *delegate=[GuideApp new];
    app.delegate=delegate;
    [app setActivationPolicy:NSApplicationActivationPolicyRegular];
    [app run];return 0;
}}
#endif
