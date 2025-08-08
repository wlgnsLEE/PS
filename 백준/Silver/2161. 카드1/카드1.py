n = int(input())
list_n = list(range(1,n+1))
list_ans = list()

while len(list_n)>1:
    list_ans.append(list_n[0])
    list_n.pop(0)
    temp = list_n[0]
    list_n.append(temp)
    list_n.pop(0)
list_ans.append(list_n[0])

for i in range(0,len(list_ans)):
    print(list_ans[i],end=" ")