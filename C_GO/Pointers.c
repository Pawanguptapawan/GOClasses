#include <stdio.h>
#include <stdlib.h>
#include <math.h>


// passing the 3-D array in function 
void Func(int (*a)[3][4]){
    //  int arr[2][3][4] = {0};
    printf("%d\n",a[1][2][3]);
    return;
}

// passing 2-D array in function
void Func2(int (*a)[2]){
    // int arr[3][2] = {
    //     {10, 20},
    //     {30, 40},
    //     {50, 60}
    // };

    printf("%d\n",a[1][0]);
    return;
}

void Func3(int *a){
    printf("%d\n",a[0]);
    return; 
}






int main()
{
    // int a[10]={1,2,3,4};   // int *a
    // int b[2][3]={{1,2,3},{4,5,6}}; // int (*b)[3]
    // int c[2][3][4]={{{1,2,3,4},{5,6,7},{8,9}},{{1,2,3,4},{5,6,7},{8,9}}}; // int (*c)[3][4]

    // int *p=a;
    // int *q=a+3;
    // printf("%p\n",p);
    // printf("%p\n",q);
    // printf("%d\n",q-p);   // it will print number of characters between 2 pointers not the sizeof all characters.
    // int a[4]={6,4,1,2};
    // int b[8]={9,8,11,10,5,7,0,4};
    // int *p=&a[1];
    // int *q=b;
    // int *r=b+2;
    // printf("%d\n",r-q);
    // printf("%d\n",q[3]);
    // printf("%d\n",b-a); // undefined value random value it is not best practices.
    // free(p);
    // free(q);
    // free(r);

    // char str[]="Standford University";
    // char a=str[1];
    // char b=*(char*)((int*)str+3); // char pointer converted into int poiter and add 12 byte more it means while converting into char pointer it skips 12 bytes and jump on the 12th character.
    // printf("%c-%c\n",a,b); // t-i
    // printf("%d\n",(int*)str+3);
    // printf("%d\n",(int*)str);
    // printf("%d\n",str);

    // int a[]={1,2,3,4,5,6};
    // int *ip=a+2;
    // int *p=(int*)((short*)ip+4);
    // int*q=(int*)((short*)(ip-2)+2);
    // printf("%d\n",*p);
    // printf("%d\n",*q);
    // free(p);
    // free(q);
    // free(ip);

    // char str[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    // char c=*(char*)((int*)str+2);
    // char d=(str+2)[3]; // F
    // printf("%c\n",c);
    // printf("%c\n",d);
    // free(c);
    // free(d);
    // int a[4]={1,2,4,5};
    // printf("%d\n",(int)(&a[2]-&a[0]));
    // printf("%d\n",(int)((char*)&a[2]-(char*)&a[0]));
    // printf("%c",(char*)1000);

    // char *str=(char*)1000;
    // long *u=(long*)str;
    // int *v=(int*)(u+1);
    // char* w=(char*)(v+2);
    // printf("%d\n",u);
    // printf("%d\n",v);
    // printf("%d\n",w);
    // // printf("%d/n",u);
    // free(str);
    // free(u);
    // free(v);
    // free(w);

    // int x[10]={12,-1,3,8,-4};
    // long *y=(long*)x;
    // int*z=(int*)((char*)(y+2)-sizeof(int));
    // printf("%d",z[-1]);
    // free(y);
    // free(z);

    // int i=6; // little endian.
    // char* c=(char*)&i;
    // printf("%d\n",*(c+3));
    // free(c);

    // int arr[]={1,2,3,4,5};
    // int *p,**q;
    // p=arr;
    // q=&p;
    // if base address is 1000 and address of p =5000 ;
    // p+1 ?  // 1000+4=1004  (p+sizeof(int))
    // q+1 ? // 5000+8=5008 (q+sizeof(int*)) sizeof(int*)=8;

    // sizeof(char*)==sizeof(int*);

    // char string[]="ABCDEFG";
    // char* ptr=string;
    // *ptr=*ptr+2;
    // ptr=ptr+2;
    // printf("%c\n",*ptr);
    // ptr--;
    // printf("%c\n",*ptr);
    // ptr=string;
    // printf("%c\n",*ptr);

    // char s[]="GATE2026";
    // char *p=s;
    // printf("%s",p+p[3]-p[1]);   // p[3]=E  p[1]=A   p[3]-p[1]=E-A = 4  ->  p=p+4;

    // int *p;
    // *p=5;
    // printf("%d",p);   // because p is not initialized then it will give warning ;

    // unsigned int x[4][3]={{1,2,3},{4,5,6},{7,8,9},{10,11,12}};
    // printf("%d,%d,%d",x+3,*(x+3),*(x+2)+3);
    // x -> first row (x+3 -> x[3] pointer address)
    // *x -> first row and first column (*(x+2)-> second row and first column pointer addredd)
    // **x -> value at first row and first column

    // a=[][]
    //  a+1 it means second row
    //  *a+1 it means second column
    //  &a+1 it means address of a complete a SO the value of &a+1 would be 1036;
    //  1000-> _ _ _
    // 1012-> _ _ _
    // 1024-> _ _ _

    // pointer to an array;
    // int (*p)[4]; // p is a pointer to an integer array of size 4;  we assign entire row to p not just an single starting element.
    //              // int* q[4];//pis an array of 4 integer pointer;

    // int a[4] = {1, 2, 3, 4};
    // p = &a; 
    // for (int i = 0; i < 4; i++)
    // {
    //     printf("%d\n", *(*p + i));
    // }




    // int (*a)[5];
    // int arr[5][5]={
    //     {1,2,3,4,5},
    //     {6,7,8,9,10},
    // };
    // a=arr;
    // ++a;
    // printf("%d",**a);


    // int a[5]={1,2,3,4,5};
    // int* ptr= &a+1;
    // printf("%d",*(ptr-1));


    // int arr[]={3,5,4,2,4,5,6};
    // int*p=arr;
    // int (*ptr)[5]=&arr;
    // printf("%d\n",*p);
    // printf("%d\n",ptr[0][3]);
    // printf("%d\n",sizeof(p));
    // printf("%d\n",sizeof(*p));
    // printf("%d\n",sizeof(ptr));
    // printf("%d\n",sizeof(*ptr));


    // int (*a)[2];
    // int arr[4][4]={{1,2,3,4},{5,6,7,8}};
    // a=arr;
    // ++a;
    // printf("%d",**a);  // 3 because after 2 intergers it will jump to the next element either in second row or another column.



    // int *arr[3];
    // int a=10,b=30,c=30;
    // arr[0]=&a;
    // arr[1]=&b;
    // arr[2]=&c;
    // for(int i=0;i<3;i++){
    //     printf("%d-%d\n",arr[i],*arr[i]);
    // }


    // char *strings[5]={
    //     "golf","Pawan"
    // };
    // for(int i=0;i<2;i++){
    //     printf("%c\n",*strings[i]);
    // }// g P
    // for(int i=0;i<2;i++){
    //     printf("%s\n",strings[i]);
    // } //golf Pawan
    // for(int i=0;i<2;i++){
    //     printf("%c\n",strings[i][1]);
    // }  // o a


    // int a[]={1,2,4,5};
    // int *b={a};

    // printf("%d\n",sizeof(b));
    // printf("%d\n",sizeof(*b));

    // char u[]="GATE";
    // char v[]="2000";
    // char w[]="IIT";
    // char* arr[]={u,v,w};
    // char **pp=arr;
    // printf("%c\n",(**pp)++);
    // printf("%c\n",**(pp++));
    // printf("%s\n",*pp);



    // * -> as pointer to
    // [] -> as array of
    // ()-> as function returning
    // *[] - pointer to array of integers


    // *p++ => *(p++) -> print value of (*p) and then p=p+1
    // (*p)++ -> print the value of (*p) and the *p=*p+1
    
    // ++*p++ -> (++(*(p++)))


    int k;
    int v[2][4]={7,3,8,6,9,4,5,1};
    // v={{7,3,8,6},{9,4,5,1}};



    int a=7;
    void *p=&a;  // it can hold any type of address either int or char or any other;
    // printf("%d",*p); it will give error because we can not directly derefrences he void pointer;
    printf("%d",(int*)p);

    // example of void pointer
    // void free(oid *ptr);
    




    








      



    

    return 0;
}