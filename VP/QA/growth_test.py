from level import test
for source,modified in [('QA/menu','QA/mmax'),('QA/r340','QA/bmax')]:
 for actor in (1,2,3,4,5,6,7,10):
  a=test(source,actor,20000);b=test(modified,actor,20000)
  print(source,actor,a,b)
  assert a[0]==b[0] and all(x<=y for x,y in zip(a,b))
