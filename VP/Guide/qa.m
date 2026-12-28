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
js(@"document.querySelector('#tabs button').click();document.querySelectorAll('details').forEach(d=>d.open=true);document.querySelectorAll('img').forEach(i=>i.loading='eager');void 0");
for(int i=0;i<40;i++){waitFor(.5);if([js(@"[...document.images].every(i=>i.complete)") boolValue])break;}
NSLog(@"gallery %@",js(@"[document.images.length,[...document.images].filter(i=>i.naturalWidth&&i.currentSrc.startsWith('file:')).length]"));
js(@"document.querySelectorAll('#tabs button')[1].click();document.querySelector('figure').scrollIntoView({block:'center'})");waitFor(1);snap(@"qa.png");
js(@"document.querySelector('.photo').click()");snap(@"zoom.png");NSLog(@"dialog %@",js(@"document.querySelector('dialog')?.open"));NSLog(@"fit %@",js(@"function fits(){let c=document.querySelector('.scrollpic');return c.scrollHeight<=c.clientHeight+1&&c.scrollWidth<=c.clientWidth+1};fits()"));
js(@"document.querySelectorAll('dialog button')[1].click()");waitFor(.25);NSLog(@"next %@",js(@"[fits(),document.querySelector('dialog p').textContent]"));js(@"document.querySelector('dialog')?.close()");
js(@"q.value='实验场';draw();document.querySelectorAll('figure')[1].scrollIntoView({block:'center'})");waitFor(.4);snap(@"map");
js(@"q.value='阿蒙提';draw();scrollTo(0,0)");snap(@"tomb");
for(NSString *term in @[@"实验场",@"雷扎德",@"水中神殿",@"里世界",@"阿蒙提"]){
 NSLog(@"%@ %@",term,js([NSString stringWithFormat:@"q.value='%@';draw();[document.images.length,document.querySelectorAll('#pages section').length,document.body.scrollWidth,document.querySelector('.original')?.href]",term]));}
}}
