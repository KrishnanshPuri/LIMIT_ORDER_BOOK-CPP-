#pragma once

#include<algorithm>
#include<array>
#include<cstdint>
#include<string_view>
#include<type_traits>

/*why using int ?? Price should be in double or float 
 three reasons : 1) No Accuracy in float
                 2) No Determinism as float is not deterministic across platforms and compilers so recovery isnt  poss
                 3) Matching becomes unfair as it could happen that two bidders have same price but one who bid earlier looses because of float represen of his big was trucncated and became lower than the other who was late 
               */
/*why using 10000 as our conversion factor ? Just Intutive as most of the payments are 4 digits usually */
// why signed ? because we might need them for calc as in case of losses
namespace exchange :: core {

using Price = std:: int64_t;

using Quantity = std:: uint32_t; // quantity cant be negative ;)

using OrderId = std:: uint64_t;

using SequenceNumber = std:: uint64_t;

using Timestamp = std:: uint64_t; // we dont specify clock type here though we have two clocks - wall clock and logical clock 

using ParticipantId = std:: uint32_t;

using MatchId = std:: uint64_t;

inline constexpr Price PRICE_SCALE = 10'000;



enum class Side : std::uint8_t { BUY = 0, SELL = 1 }; // we specifically mentioned the type to be of 8 bits as by default enum class is of 4 bytes and we want to save memory as this will be used in every order and trade

enum class OrderType : std :: uint8_t {LIMIT,MARKET,IOC,FOK,GTC,STOP,STOP_LIMIT,ICEBERG,POST_ONLY};

enum class OrderStatus : std::uint8_t {NEW,ACCEPTED,PARTIALLY_FILLED,FILLED,CANCELLED,REJECTED,EXPIRED};

using Symbol = std :: array<char,8>; // Its symbols of each stock like GOOG,AAPL etc all are 4 chars rest 4 are padded with null 

// why not using String ?? Because in Memory string works like a pointer,size,capacity whhich is around 24 B why to use it then :) 


constexpr Symbol make_symbol(std:: string_view s)noexcept{
 Symbol sym{}; // initialize 8 B with /0
 int sz = std :: min (s.size(),sym.size());
 for(std::size_t i=0;i<sz;i++){
  sym[i]=s[i];
 }
return sym;
}

// by making our own array initializer in code just doing Symbol stock = make_symb("GOOG"); will do our work than doing Symbol stock = {'G','O','O','G','\0','\0','\0','\0'}; 

// this does opp takes in symbol return string view
constexpr std:: string_view symbol_to_view(const Symbol &sym) noexcept{
std :: size_t sz = 0;
while(sz<sym.size() && sym[sz]!='\0') sz++;
return std::string_view(sym.data(),sz);
}


// its for using as a comparator in map as we will store orders for each stock 
struct SymbolLess{

  constexpr bool operator()(const Symbol &lhs , const Symbol &rhs) const noexcept{
    return std:: lexicographical_compare(lhs.begin(),lhs.end(),rhs.begin(),rhs.end());
  }
};



static_assert(std::is_trivially_copyable_v<Price>);
static_assert(std::is_trivially_copyable_v<Quantity>);
static_assert(std::is_trivially_copyable_v<OrderId>);
static_assert(std::is_trivially_copyable_v<SequenceNumber>);
static_assert(std::is_trivially_copyable_v<Timestamp>);
static_assert(std::is_trivially_copyable_v<ParticipantId>);
static_assert(std::is_trivially_copyable_v<MatchId>);
static_assert(std::is_trivially_copyable_v<Symbol>);
static_assert(std::is_trivially_copyable_v<Side>);
static_assert(std::is_trivially_copyable_v<OrderType>);
static_assert(std::is_trivially_copyable_v<OrderStatus>);





}