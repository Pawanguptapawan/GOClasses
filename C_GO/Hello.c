// int (4 bytes) -> signed and unsigned
// char (1 byte) -> signed and unsigned
// float (4 bytes)
// double (8 bytes)
// short(2 bytes) -> signed and unsigned
// long (4 bytes)

//
// source_program(hello.c) -> preprocessor(cpp) -> hello.i -> compiler -> hello.s -> Assembler -> hello.o ->Linker -> Hello(executable object program in binary)->Loader
//
//

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// #include<extern_class>

// # define long long LL

void data_types()
{
    printf("%d\n", sizeof(int));
    printf("%d\n", sizeof(char));
    printf("%d\n", sizeof(float));
    printf("%d\n", sizeof(double));
    printf("%d\n", sizeof(signed int));
    printf("%d\n", sizeof(unsigned int));
    printf("%d\n", sizeof(long long));
    printf("%d\n", sizeof(long double));
    printf("%d\n", sizeof(double));
    printf("%d\n", sizeof(short));
}

// char and short and int are integer family.
// ASCII for 'a' = 97 'z'= 122  'A'= 65 'B'=90
void char_to_int()
{
    char c = 'Z';
    printf("%c\n", c);
    printf("%d", c);
}

// Type conversion

// short/char -> int -> unsignedint -> long int -> unsigned long int -> float -> double -> long double
// low priority data type convert it into high priority implicitly.
// if we mention a type or when we convert a result by assigning the datatype , it is called explicit conversion.

void type_conversion()
{
    // int a=10;
    // int b=3;
    // float result;
    // result=a/b;
    // printf("%f\n",result);

    // // (int)3.0000 -> 3
    // signed int a=1000;
    // int b=-1; //convert it into unsigned by converting it into 2's complement form.
    // if(a>b) printf("a is big");
    // else printf("b");

    float a = 10;
    float b = 3;
    int result = a / b; // implicit conversion.
    // int result=(int)a/b; //explicit conversion.
    printf("%d", result);
}

void switch_case()
{
    int num = 2;
    switch (num)
    {
        printf("Hey"); // this is not printed.
        // case num:    // this is not valid we can not keep any variable here.
        // code

        // case 2:
        //     printf("%d",num);

        // case 1:
        //     printf("%d",num);

        // default:
        //     printf("%d\n",num);

        // output: 2 2 2

        // default:
        //     printf("%d\n",num);
        // case 2:
        //     printf("%d first\n",num);
        // case 1:
        //     printf("%d second\n",num);
        // }
        // output: 2 first 2 second
        // The default is not executed, because a matching case 2 exists.

    default:
        printf("%d\n", num);
    case 5:
        printf("%d first\n", num);
    case 10:
        printf("%d second\n", num);
        // output : 2  2 first  2 second
        // No case matches. I'll start at default
    }
}

// truncation (higher bits to lower bits)
void question1()
{
    int i = -3;
    unsigned short u;
    u = i;
    printf("%u\n", u);
    printf("%d\n", u);
}

// extensuion (lower bits to higher bits);
void question2()
{
    // signed short ix=-3; //short to int.
    // printf("%u  ",ix);
    // printf("%d   ",ix);

    // signed char a=100;
    // signed char b=200;
    // signed int c =a+b;
    // printf("%d %d %d\n",a,b,c);

    // signed int k=-4;
    // printf("%u",k);
    // printf("%d",k);

    // int a=1;
    // int x=a?++a:0;
    // // x=a if ++a else 0
    // printf("%d",x);

    // int i=2;
    // int j=3,k=0;
    // int p;
    // p=(i,j,k); // i-> j-> k
    // printf("%d",p);

    // int var=- -3;
    // printf("%d",var);

    // int a,b,c,d;
    // a=3;
    // b=5;
    // c=a,b; // c <- a and b is seperate;
    // d=(a,b);
    // printf("%d %d %d %d",a,b,c,d);
    int a = 10, b = 5, c = 3;
    b != !a;
    c = !!a;                        // !a -> not of a -> a is True and not of a is False,
    printf("%d\t%d\t%d", b, c, !a); // 5  1  0
}

// | Format | Data type                   | Example     |
// | ------ | --------------------------- | ----------- |
// | `%d`   | `int`                       | `10`        |
// | `%i`   | `int`                       | `10`        |
// | `%u`   | `unsigned int`              | `10`        |
// | `%c`   | `char`                      | `'A'`       |
// | `%f`   | `float`                     | `3.14`      |
// | `%lf`  | `double` *(mainly `scanf`)* | `3.14`      |
// | `%e`   | Scientific notation         | `3.14e+00`  |
// | `%g`   | Shorter of `%f` / `%e`      | `3.14`      |
// | `%s`   | String (`char *`)           | `"Hello"`   |
// | `%p`   | Pointer address             | `0x7ffe...` |
// | `%x`   | Hexadecimal                 | `ff`        |
// | `%X`   | Hexadecimal uppercase       | `FF`        |
// | `%o`   | Octal                       | `17`        |
// | `%%`   | Literal `%`                 | `%`         |

// int add(int a,int b);
// void mul(int,int);

void mul(int a, int b)
{
    printf("%d", a * b);
    return;
}
int add(int a, int b)
{
    return a + b;
}

int j(int x, int y)
{
    x = 2 * x + y;
    return x;
}

// storage classes
// auto , register ,static , extern

// 1. Auto storage class
//      Storage-Stack (RAM) Local variable
//      Initial value - garbage
//      Scope - within block
//      Life Time - end of block
//      in C local variable are automatically auto by default, so specifying auto in optional.

void auto_storage_class()
{
    auto int i = 10;
    printf("%d", i);
    return;
}

// 2. Static Storage class
//      Scope : Local  and global
//      Default Value : Zero
//      Memory Location : RAM
//      LifeTime : Till the end of the program
//      It need one time definition. Once it is defined it cannot defined again. it's copy shared among all instance. just like Java static menthod or variables.
static int add3(int a, int b)
{
    return a + b;
}
static int y = 5;
void static_storage_class()
{
    printf("%d\n", add3(3, 4));
    static int y;
    y++;
    printf("%d\n", y);
}

// 3. Register Storage Class
//      same functionality as auto variables. Diff is that the compiler tries to store as that of the auto variables.The only diff is that the compiler tries to store these variable in register of the microprocessor if a free register is available making it much faster that any of the other variable.
//      scope: Local
//      Default value : garbage value
//      Memory location : Register in CPU or RAM
//      LifeTime : Till the end of it's scope

void register_storage_class()
{

    register int i;
    for (i = 0; i < 1000000; i++)
    {
        printf("%d\n", i);
    }
    return;
}

// 4 . Extern Storage class
//       it tells us that the variable is defined elsewhere ans not within the same block where it is used. basically the value is assigned to it in a different block and this can be overwritten/changed in a different block as well.
//  by default functions are extern no  need to specify extern keyword in front of function.
//  static function can not be use in other files.because it is not extern storage class.
//       Scope : Global
//       Default value : Zero
//       Memory Allocation : RAM
//       LifeTime : Till the end of the program.

// void extern_storage_class(){
//     extern int max;
//     extern int add2(int a,int b);
//     printf("%d\n",add2(2,3));
//     printf("%d\n",max);
//     max=6;
// }

int a;
void fun(void)
{
    extern int a;
    static char j = 'E';
    printf("%c  %d", ++j, ++a);
}

int i = 20;
void r()
{
    static int j;
    if (i < 10)
    {
        i = 3;
        printf("%d\n", i);
    }
    printf("%d\n", i + j);
    i++;
    j++;
}

void func2(int);
void func1(int n)
{
    if (n == 0)
        return;
    printf("%d", n);
    func2(n - 2);
    printf("%d", n);
}

void func2(int n)
{
    if (n == 0)
        return;
    printf("%d", n);
    func1(++n);
    printf("%d", n);
}

// Pointer

void String_pointer()
{
    char s[5] = "abcd";
    int i = 0;
    while (s[i] != '\0')
    {
        printf("%c", s[i]);
        i++;
        printf("%c", s[i]);
    }
}

void array_pointer()
{
    int a[10] = {1, 2, 3, 4, 5, 5};
    int *p = a;
    printf("%d", 3 [a]); // 3[a] = *(3+a)
    // a=p+1;  compilation error
}

void SizeOF()
{
    int i = 2;
    printf("%d ", sizeof(i++)); // 4
    printf("%d ", i);           // 2
    // sizeof operator just check the number of bytes or type of the value given in sizeof ,  not the actual value.
    // it does not evaluate expression.
    int a[10] = {1, 2, 3, 4, 5, 5}; // remaining space filled by 0.
    int *p = &(a[1]);
    printf("%d ", sizeof(a)); // 40
    printf("%d ", sizeof(p)); // 4
    // for(int i=0;i<sizeof(a)/sizeof(a[0]);i++){
    //     printf("%d\n",*(p+i));
    // }
    // printf("%d\t",a[9]);
    printf("%d %d", a[0], p[-1]); // p[-1]=p-1 -> *(--p)
}

int main()
{
    // char a=30,b=40;
    // char d=a*b;
    // printf("%d\n",d);
    // printf("%d\n",a*b);

    // signed char f=-65;
    // printf("%d\n",f);

    // printf("%s\n",f);

    // type_conversion();

    // switch_case();

    // question2();

    // int res=add(2,3);
    // // printf("%d",res);
    // mul(2,3);
    // int x=2,y=5;
    // y=j(y,x);
    // x=j(y,x);
    // printf("%d",x);

    // auto_storage_class();

    // static_storage_class();
    // printf("%d\n",y);
    // static_storage_class();
    // printf("%d\n",y);

    // register_storage_class();

    // extern_storage_class();
    // extern int max;
    // printf("%d\n",max);

    // fun();
    // {
    //     printf("Hello");
    // }

    // int i=5;
    // printf("%d\n",i);
    // r();
    // printf("%d\n",i);
    // r();
    // func1(5);

    // String_pointer();
    // array_pointer();
    // SizeOF();

    // int pid=fork();
    // // printf("Hello");
    // if(pid>0){
    //     printf("Parent process");
    // }

    // else{
    //     printf("Child");
    // }

    

    


    return 0;
}
