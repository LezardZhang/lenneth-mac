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
w=[[WKWebView alloc]initWithFrame:NSMakeRect(0,0,1024,900) configuration:config];
for(NSString *page in @[@"chart2",@"seraphic",@"chart1",@"world",@"ang"]){
[w loadRequest:[NSURLRequest requestWithURL:[NSURL URLWithString:[page isEqual:@"ang"]?@"https://www.ffsky.com/article/bc5739_a8237.aspx":[page isEqual:@"world"]?@"https://www.seiju.info/vp/world.html":[NSString stringWithFormat:@"https://www.seiju.info/vp/chart/%@.html",page]]]];
waitFor(.5);for(int i=0;w.loading&&i<40;i++)waitFor(.3);
NSLog(@"%@ %@",page,js(@"JSON.stringify([...document.images].map(x=>[x.src.split('/').pop(),x.naturalWidth,x.naturalHeight]))"));
if([page isEqual:@"ang"]) continue;
js(@"window.maps=[...document.images].filter(i=>!i.src.includes('/img/')&&!i.src.includes('logo')&&i.naturalWidth>80);void 0");
for(int i=0;i<[js(@"maps.length") intValue];i++){
NSString *file=js([NSString stringWithFormat:@"var im=maps[%d]; im.style.cssText='position:fixed;left:0;top:0;width:auto;max-width:100vw;max-height:100vh;background:white;z-index:99999';im.src.split('/').pop()",i]);
snap([@"checks/" stringByAppendingString:file]);js(@"im.removeAttribute('style')");}
}}
}