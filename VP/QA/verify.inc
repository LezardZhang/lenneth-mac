if(smoke){
 static int count;
 if(++count==160){
 fprintf(stderr,"boot frame %u x %u, card=%zu, sound=%d\n",width,height,cardSize(),audio.isRunning);
 if(!width||!height||cardSize()!=131072)exit(3);
 VPGuideShow();
 }
 if(count==260){
 for(NSWindow *w in NSApp.windows)if([w.contentView isKindOfClass:NSClassFromString(@"WKWebView")]){
  [(id)w.contentView evaluateJavaScript:@"document.querySelectorAll('#tabs button').length" completionHandler:^(id v,NSError*err){fprintf(stderr,"tabs %d\n",[v intValue]);}];
 }
 if(!saveCard(true))exit(4);
 for(int i=1;i<=4;i++)if(!swapDisc(i%4)||memcmp(card(),lastCard.bytes,131072))exit(5);
 }
 if(count==350){fprintf(stderr,"QA complete\n");[NSApp terminate:nil];}
}
