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

}

enum class Side : std::uint8_t { BUY = 0, SELL = 1 }; // we specifically mentioned the type to be of 8 bits as by default enum class is of 4 bytes and we want to save memory as this will be used in every order and trade

enum class OrderType : std :: uint8_t {LIMIT,MARKET,IOC,FOK,GTC,STOP,STOP_LIMIT,ICEBERG,POST_ONLY};