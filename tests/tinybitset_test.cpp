#include "../states.h"
#include "../position.h"
#include "../utils/tiny_bitset.h"
void qp(tiny_bitset x){
    std::cout
        << "x.getData() : " << x.getData() << '\n'
        << "x.all()     : " << x.all() << '\n' 
        << "x.all(5)    : " << x.all(5) << '\n' 
        << "x.any()     : " << x.any() << '\n' 
        << "x.any(5)    : " << x.any(5) << '\n' 
        << "x.none()    : " << x.none() << '\n' 
        << "x.none(5)   : " << x.none(5) << '\n' 
        << "x[]         : " << x << '\n'
    << '\n'; 
}
int main(int argc, char** argv){  
    std::string s = "rnbq1bn1/ppp1pk1r/7p/3pPppP/8/5N2/PPPPKPP1/RNBQ1B1R w - g6 0 7";
    std::bitset<1> bs = 1;
    tiny_bitset bs2 = 1;
    if (argc == 2) 
        bs2 = std::stoi(argv[1]);
    bs2.reset();
    bs2.set(0);
    bs2.set(1);
    bs2.set(2);
    bs2.set(3);
    bs.reset();
    ChessState cs(s);

    ChessPosition csp(cs);
    cs.print();
    std::cout << sizeof(cs) << std::endl;
    std::cout << sizeof(csp) << std::endl;
    std::cout << sizeof(bs) << std::endl;
    std::cout << sizeof(bs2) << std::endl;
    
    qp(bs2);
    return 0;
}