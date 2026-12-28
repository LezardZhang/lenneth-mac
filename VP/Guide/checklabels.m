#import <Cocoa/Cocoa.h>
#import <WebKit/WebKit.h>
static WKWebView *w;
static void waitFor(double s){NSDate *end=[NSDate dateWithTimeIntervalSinceNow:s];while(end.timeIntervalSinceNow>0)[NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.05]];}
static id js(NSString *src){
__block BOOL done=NO;__block id result;
[w evaluateJavaScript:src completionHandler:^(id r,NSError *e){result=r;if(e)NSLog(@"%@",e);done=YES;}];
for(int i=0;!done&&i<120;i++)waitFor(.05);return result;
}
static void snap(NSString *name){
waitFor(.35);__block BOOL done=NO;
[w takeSnapshotWithConfiguration:nil completionHandler:^(NSImage *img,NSError *err){
NSBitmapImageRep *rep=[NSBitmapImageRep imageRepWithData:img.TIFFRepresentation];
[[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}]writeToFile:name atomically:YES];done=YES;}];
while(!done)waitFor(.05);
}
int main(){@autoreleasepool{
[NSApplication sharedApplication];[NSApp setActivationPolicy:NSApplicationActivationPolicyProhibited];
WKWebViewConfiguration *config=[WKWebViewConfiguration new];config.websiteDataStore=WKWebsiteDataStore.nonPersistentDataStore;
w=[[WKWebView alloc]initWithFrame:NSMakeRect(0,0,520,720) configuration:config];
NSURL *url=[NSURL fileURLWithPath:@"../英灵手册.app/Contents/Resources/guide.html"];
[w loadFileURL:url allowingReadAccessToURL:url.URLByDeletingLastPathComponent];
waitFor(1);NSLog(@"init %@",js(@"document.title+' '+document.querySelectorAll('#tabs button').length"));
[w setFrame:NSMakeRect(0,0,1440,1300)];
js(@"window.paths=Object.keys(layers);function sheet(n){document.body.replaceChildren();document.body.style='display:grid;grid-template-columns:repeat(5,1fr);gap:4px';for(let path of paths.slice(n,n+25)){let i=make('img','');i.src=path;document.body.append(frame(i,path))}};sheet(0)");waitFor(.6);snap(@"checks/l0.png");
js(@"sheet(25)");waitFor(.5);snap(@"checks/l1.png");js(@"sheet(50)");waitFor(.5);snap(@"checks/l2.png");}}
