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
js(@"state.tab='第2章';draw();let maps=[...document.querySelectorAll('.photo')];maps.find(m=>m.querySelector('img').src.includes('originals/3ea029b82d01d7.jpg')).click()");
for(int i=0;i<4;i++){waitFor(.6);NSLog(@"%@",js(@"var letItem=()=>{let img=document.querySelector('dialog img');return [img.complete,img.naturalWidth,img.width,img.height,img.currentSrc]};letItem()"));snap([NSString stringWithFormat:@"checks/demo%d.png",i]);js(@"document.querySelectorAll('dialog button')[1].click()");}
}}
