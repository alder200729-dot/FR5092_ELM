/*
 * main_dsp.c
 *
 *  Created on: 2022年12月31日
 *      Author: Administrator
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "FreeRTOS.h"
#include "NatureDSP_Signal.h"
#include "system_fr509x.h"

const static complex_fract16 twiddle[] = {
    0 + 32767i,
    -201 + 32767i,
    -402 + 32766i,
    -603 + 32762i,
    -804 + 32758i,
    -1005 + 32753i,
    -1206 + 32746i,
    -1407 + 32738i,
    -1608 + 32729i,
    -1809 + 32718i,
    -2009 + 32706i,
    -2210 + 32693i,
    -2411 + 32679i,
    -2611 + 32664i,
    -2811 + 32647i,
    -3012 + 32629i,
    -3212 + 32610i,
    -3412 + 32590i,
    -3612 + 32568i,
    -3812 + 32546i,
    -4011 + 32522i,
    -4211 + 32496i,
    -4410 + 32470i,
    -4609 + 32442i,
    -4808 + 32413i,
    -5007 + 32383i,
    -5205 + 32352i,
    -5404 + 32319i,
    -5602 + 32286i,
    -5800 + 32251i,
    -5998 + 32214i,
    -6195 + 32177i,
    -6393 + 32138i,
    -6590 + 32099i,
    -6787 + 32058i,
    -6983 + 32015i,
    -7180 + 31972i,
    -7376 + 31927i,
    -7571 + 31881i,
    -7767 + 31834i,
    -7962 + 31786i,
    -8157 + 31737i,
    -8351 + 31686i,
    -8546 + 31634i,
    -8740 + 31581i,
    -8933 + 31527i,
    -9127 + 31471i,
    -9319 + 31415i,
    -9512 + 31357i,
    -9704 + 31298i,
    -9896 + 31238i,
    -10088 + 31177i,
    -10279 + 31114i,
    -10469 + 31050i,
    -10660 + 30986i,
    -10850 + 30920i,
    -11039 + 30853i,
    -11228 + 30784i,
    -11417 + 30715i,
    -11605 + 30644i,
    -11793 + 30572i,
    -11980 + 30499i,
    -12167 + 30425i,
    -12354 + 30350i,
    -12540 + 30274i,
    -12725 + 30196i,
    -12910 + 30118i,
    -13095 + 30038i,
    -13279 + 29957i,
    -13463 + 29875i,
    -13646 + 29792i,
    -13828 + 29707i,
    -14010 + 29622i,
    -14192 + 29535i,
    -14373 + 29448i,
    -14553 + 29359i,
    -14733 + 29269i,
    -14912 + 29178i,
    -15091 + 29086i,
    -15269 + 28993i,
    -15447 + 28899i,
    -15624 + 28803i,
    -15800 + 28707i,
    -15976 + 28610i,
    -16151 + 28511i,
    -16326 + 28411i,
    -16500 + 28311i,
    -16673 + 28209i,
    -16846 + 28106i,
    -17018 + 28002i,
    -17190 + 27897i,
    -17361 + 27791i,
    -17531 + 27684i,
    -17700 + 27576i,
    -17869 + 27467i,
    -18037 + 27357i,
    -18205 + 27246i,
    -18372 + 27133i,
    -18538 + 27020i,
    -18703 + 26906i,
    -18868 + 26791i,
    -19032 + 26674i,
    -19195 + 26557i,
    -19358 + 26439i,
    -19520 + 26320i,
    -19681 + 26199i,
    -19841 + 26078i,
    -20001 + 25956i,
    -20160 + 25833i,
    -20318 + 25708i,
    -20475 + 25583i,
    -20632 + 25457i,
    -20788 + 25330i,
    -20943 + 25202i,
    -21097 + 25073i,
    -21251 + 24943i,
    -21403 + 24812i,
    -21555 + 24680i,
    -21706 + 24548i,
    -21856 + 24414i,
    -22006 + 24279i,
    -22154 + 24144i,
    -22302 + 24008i,
    -22449 + 23870i,
    -22595 + 23732i,
    -22740 + 23593i,
    -22884 + 23453i,
    -23028 + 23312i,
    -23170 + 23170i,
    -23312 + 23028i,
    -23453 + 22884i,
    -23593 + 22740i,
    -23732 + 22595i,
    -23870 + 22449i,
    -24008 + 22302i,
    -24144 + 22154i,
    -24279 + 22006i,
    -24414 + 21856i,
    -24548 + 21706i,
    -24680 + 21555i,
    -24812 + 21403i,
    -24943 + 21251i,
    -25073 + 21097i,
    -25202 + 20943i,
    -25330 + 20788i,
    -25457 + 20632i,
    -25583 + 20475i,
    -25708 + 20318i,
    -25833 + 20160i,
    -25956 + 20001i,
    -26078 + 19841i,
    -26199 + 19681i,
    -26320 + 19520i,
    -26439 + 19358i,
    -26557 + 19195i,
    -26674 + 19032i,
    -26791 + 18868i,
    -26906 + 18703i,
    -27020 + 18538i,
    -27133 + 18372i,
    -27246 + 18205i,
    -27357 + 18037i,
    -27467 + 17869i,
    -27576 + 17700i,
    -27684 + 17531i,
    -27791 + 17361i,
    -27897 + 17190i,
    -28002 + 17018i,
    -28106 + 16846i,
    -28209 + 16673i,
    -28311 + 16500i,
    -28411 + 16326i,
    -28511 + 16151i,
    -28610 + 15976i,
    -28707 + 15800i,
    -28803 + 15624i,
    -28899 + 15447i,
    -28993 + 15269i,
    -29086 + 15091i,
    -29178 + 14912i,
    -29269 + 14733i,
    -29359 + 14553i,
    -29448 + 14373i,
    -29535 + 14192i,
    -29622 + 14010i,
    -29707 + 13828i,
    -29792 + 13646i,
    -29875 + 13463i,
    -29957 + 13279i,
    -30038 + 13095i,
    -30118 + 12910i,
    -30196 + 12725i,
    -30274 + 12540i,
    -30350 + 12354i,
    -30425 + 12167i,
    -30499 + 11980i,
    -30572 + 11793i,
    -30644 + 11605i,
    -30715 + 11417i,
    -30784 + 11228i,
    -30853 + 11039i,
    -30920 + 10850i,
    -30986 + 10660i,
    -31050 + 10469i,
    -31114 + 10279i,
    -31177 + 10088i,
    -31238 + 9896i,
    -31298 + 9704i,
    -31357 + 9512i,
    -31415 + 9319i,
    -31471 + 9127i,
    -31527 + 8933i,
    -31581 + 8740i,
    -31634 + 8546i,
    -31686 + 8351i,
    -31737 + 8157i,
    -31786 + 7962i,
    -31834 + 7767i,
    -31881 + 7571i,
    -31927 + 7376i,
    -31972 + 7180i,
    -32015 + 6983i,
    -32058 + 6787i,
    -32099 + 6590i,
    -32138 + 6393i,
    -32177 + 6195i,
    -32214 + 5998i,
    -32251 + 5800i,
    -32286 + 5602i,
    -32319 + 5404i,
    -32352 + 5205i,
    -32383 + 5007i,
    -32413 + 4808i,
    -32442 + 4609i,
    -32470 + 4410i,
    -32496 + 4211i,
    -32522 + 4011i,
    -32546 + 3812i,
    -32568 + 3612i,
    -32590 + 3412i,
    -32610 + 3212i,
    -32629 + 3012i,
    -32647 + 2811i,
    -32664 + 2611i,
    -32679 + 2411i,
    -32693 + 2210i,
    -32706 + 2009i,
    -32718 + 1809i,
    -32729 + 1608i,
    -32738 + 1407i,
    -32746 + 1206i,
    -32753 + 1005i,
    -32758 + 804i,
    -32762 + 603i,
    -32766 + 402i,
    -32767 + 201i,
    0 + 32767i,
    -402 + 32766i,
    -804 + 32758i,
    -1206 + 32746i,
    -1608 + 32729i,
    -2009 + 32706i,
    -2411 + 32679i,
    -2811 + 32647i,
    -3212 + 32610i,
    -3612 + 32568i,
    -4011 + 32522i,
    -4410 + 32470i,
    -4808 + 32413i,
    -5205 + 32352i,
    -5602 + 32286i,
    -5998 + 32214i,
    -6393 + 32138i,
    -6787 + 32058i,
    -7180 + 31972i,
    -7571 + 31881i,
    -7962 + 31786i,
    -8351 + 31686i,
    -8740 + 31581i,
    -9127 + 31471i,
    -9512 + 31357i,
    -9896 + 31238i,
    -10279 + 31114i,
    -10660 + 30986i,
    -11039 + 30853i,
    -11417 + 30715i,
    -11793 + 30572i,
    -12167 + 30425i,
    -12540 + 30274i,
    -12910 + 30118i,
    -13279 + 29957i,
    -13646 + 29792i,
    -14010 + 29622i,
    -14373 + 29448i,
    -14733 + 29269i,
    -15091 + 29086i,
    -15447 + 28899i,
    -15800 + 28707i,
    -16151 + 28511i,
    -16500 + 28311i,
    -16846 + 28106i,
    -17190 + 27897i,
    -17531 + 27684i,
    -17869 + 27467i,
    -18205 + 27246i,
    -18538 + 27020i,
    -18868 + 26791i,
    -19195 + 26557i,
    -19520 + 26320i,
    -19841 + 26078i,
    -20160 + 25833i,
    -20475 + 25583i,
    -20788 + 25330i,
    -21097 + 25073i,
    -21403 + 24812i,
    -21706 + 24548i,
    -22006 + 24279i,
    -22302 + 24008i,
    -22595 + 23732i,
    -22884 + 23453i,
    -23170 + 23170i,
    -23453 + 22884i,
    -23732 + 22595i,
    -24008 + 22302i,
    -24279 + 22006i,
    -24548 + 21706i,
    -24812 + 21403i,
    -25073 + 21097i,
    -25330 + 20788i,
    -25583 + 20475i,
    -25833 + 20160i,
    -26078 + 19841i,
    -26320 + 19520i,
    -26557 + 19195i,
    -26791 + 18868i,
    -27020 + 18538i,
    -27246 + 18205i,
    -27467 + 17869i,
    -27684 + 17531i,
    -27897 + 17190i,
    -28106 + 16846i,
    -28311 + 16500i,
    -28511 + 16151i,
    -28707 + 15800i,
    -28899 + 15447i,
    -29086 + 15091i,
    -29269 + 14733i,
    -29448 + 14373i,
    -29622 + 14010i,
    -29792 + 13646i,
    -29957 + 13279i,
    -30118 + 12910i,
    -30274 + 12540i,
    -30425 + 12167i,
    -30572 + 11793i,
    -30715 + 11417i,
    -30853 + 11039i,
    -30986 + 10660i,
    -31114 + 10279i,
    -31238 + 9896i,
    -31357 + 9512i,
    -31471 + 9127i,
    -31581 + 8740i,
    -31686 + 8351i,
    -31786 + 7962i,
    -31881 + 7571i,
    -31972 + 7180i,
    -32058 + 6787i,
    -32138 + 6393i,
    -32214 + 5998i,
    -32286 + 5602i,
    -32352 + 5205i,
    -32413 + 4808i,
    -32470 + 4410i,
    -32522 + 4011i,
    -32568 + 3612i,
    -32610 + 3212i,
    -32647 + 2811i,
    -32679 + 2411i,
    -32706 + 2009i,
    -32729 + 1608i,
    -32746 + 1206i,
    -32758 + 804i,
    -32766 + 402i,
    -32768 + 0i,
    -32766 + -402i,
    -32758 + -804i,
    -32746 + -1206i,
    -32729 + -1608i,
    -32706 + -2009i,
    -32679 + -2411i,
    -32647 + -2811i,
    -32610 + -3212i,
    -32568 + -3612i,
    -32522 + -4011i,
    -32470 + -4410i,
    -32413 + -4808i,
    -32352 + -5205i,
    -32286 + -5602i,
    -32214 + -5998i,
    -32138 + -6393i,
    -32058 + -6787i,
    -31972 + -7180i,
    -31881 + -7571i,
    -31786 + -7962i,
    -31686 + -8351i,
    -31581 + -8740i,
    -31471 + -9127i,
    -31357 + -9512i,
    -31238 + -9896i,
    -31114 + -10279i,
    -30986 + -10660i,
    -30853 + -11039i,
    -30715 + -11417i,
    -30572 + -11793i,
    -30425 + -12167i,
    -30274 + -12540i,
    -30118 + -12910i,
    -29957 + -13279i,
    -29792 + -13646i,
    -29622 + -14010i,
    -29448 + -14373i,
    -29269 + -14733i,
    -29086 + -15091i,
    -28899 + -15447i,
    -28707 + -15800i,
    -28511 + -16151i,
    -28311 + -16500i,
    -28106 + -16846i,
    -27897 + -17190i,
    -27684 + -17531i,
    -27467 + -17869i,
    -27246 + -18205i,
    -27020 + -18538i,
    -26791 + -18868i,
    -26557 + -19195i,
    -26320 + -19520i,
    -26078 + -19841i,
    -25833 + -20160i,
    -25583 + -20475i,
    -25330 + -20788i,
    -25073 + -21097i,
    -24812 + -21403i,
    -24548 + -21706i,
    -24279 + -22006i,
    -24008 + -22302i,
    -23732 + -22595i,
    -23453 + -22884i,
    -23170 + -23170i,
    -22884 + -23453i,
    -22595 + -23732i,
    -22302 + -24008i,
    -22006 + -24279i,
    -21706 + -24548i,
    -21403 + -24812i,
    -21097 + -25073i,
    -20788 + -25330i,
    -20475 + -25583i,
    -20160 + -25833i,
    -19841 + -26078i,
    -19520 + -26320i,
    -19195 + -26557i,
    -18868 + -26791i,
    -18538 + -27020i,
    -18205 + -27246i,
    -17869 + -27467i,
    -17531 + -27684i,
    -17190 + -27897i,
    -16846 + -28106i,
    -16500 + -28311i,
    -16151 + -28511i,
    -15800 + -28707i,
    -15447 + -28899i,
    -15091 + -29086i,
    -14733 + -29269i,
    -14373 + -29448i,
    -14010 + -29622i,
    -13646 + -29792i,
    -13279 + -29957i,
    -12910 + -30118i,
    -12540 + -30274i,
    -12167 + -30425i,
    -11793 + -30572i,
    -11417 + -30715i,
    -11039 + -30853i,
    -10660 + -30986i,
    -10279 + -31114i,
    -9896 + -31238i,
    -9512 + -31357i,
    -9127 + -31471i,
    -8740 + -31581i,
    -8351 + -31686i,
    -7962 + -31786i,
    -7571 + -31881i,
    -7180 + -31972i,
    -6787 + -32058i,
    -6393 + -32138i,
    -5998 + -32214i,
    -5602 + -32286i,
    -5205 + -32352i,
    -4808 + -32413i,
    -4410 + -32470i,
    -4011 + -32522i,
    -3612 + -32568i,
    -3212 + -32610i,
    -2811 + -32647i,
    -2411 + -32679i,
    -2009 + -32706i,
    -1608 + -32729i,
    -1206 + -32746i,
    -804 + -32758i,
    -402 + -32766i,
    0 + 32767i,
    -603 + 32762i,
    -1206 + 32746i,
    -1809 + 32718i,
    -2411 + 32679i,
    -3012 + 32629i,
    -3612 + 32568i,
    -4211 + 32496i,
    -4808 + 32413i,
    -5404 + 32319i,
    -5998 + 32214i,
    -6590 + 32099i,
    -7180 + 31972i,
    -7767 + 31834i,
    -8351 + 31686i,
    -8933 + 31527i,
    -9512 + 31357i,
    -10088 + 31177i,
    -10660 + 30986i,
    -11228 + 30784i,
    -11793 + 30572i,
    -12354 + 30350i,
    -12910 + 30118i,
    -13463 + 29875i,
    -14010 + 29622i,
    -14553 + 29359i,
    -15091 + 29086i,
    -15624 + 28803i,
    -16151 + 28511i,
    -16673 + 28209i,
    -17190 + 27897i,
    -17700 + 27576i,
    -18205 + 27246i,
    -18703 + 26906i,
    -19195 + 26557i,
    -19681 + 26199i,
    -20160 + 25833i,
    -20632 + 25457i,
    -21097 + 25073i,
    -21555 + 24680i,
    -22006 + 24279i,
    -22449 + 23870i,
    -22884 + 23453i,
    -23312 + 23028i,
    -23732 + 22595i,
    -24144 + 22154i,
    -24548 + 21706i,
    -24943 + 21251i,
    -25330 + 20788i,
    -25708 + 20318i,
    -26078 + 19841i,
    -26439 + 19358i,
    -26791 + 18868i,
    -27133 + 18372i,
    -27467 + 17869i,
    -27791 + 17361i,
    -28106 + 16846i,
    -28411 + 16326i,
    -28707 + 15800i,
    -28993 + 15269i,
    -29269 + 14733i,
    -29535 + 14192i,
    -29792 + 13646i,
    -30038 + 13095i,
    -30274 + 12540i,
    -30499 + 11980i,
    -30715 + 11417i,
    -30920 + 10850i,
    -31114 + 10279i,
    -31298 + 9704i,
    -31471 + 9127i,
    -31634 + 8546i,
    -31786 + 7962i,
    -31927 + 7376i,
    -32058 + 6787i,
    -32177 + 6195i,
    -32286 + 5602i,
    -32383 + 5007i,
    -32470 + 4410i,
    -32546 + 3812i,
    -32610 + 3212i,
    -32664 + 2611i,
    -32706 + 2009i,
    -32738 + 1407i,
    -32758 + 804i,
    -32767 + 201i,
    -32766 + -402i,
    -32753 + -1005i,
    -32729 + -1608i,
    -32693 + -2210i,
    -32647 + -2811i,
    -32590 + -3412i,
    -32522 + -4011i,
    -32442 + -4609i,
    -32352 + -5205i,
    -32251 + -5800i,
    -32138 + -6393i,
    -32015 + -6983i,
    -31881 + -7571i,
    -31737 + -8157i,
    -31581 + -8740i,
    -31415 + -9319i,
    -31238 + -9896i,
    -31050 + -10469i,
    -30853 + -11039i,
    -30644 + -11605i,
    -30425 + -12167i,
    -30196 + -12725i,
    -29957 + -13279i,
    -29707 + -13828i,
    -29448 + -14373i,
    -29178 + -14912i,
    -28899 + -15447i,
    -28610 + -15976i,
    -28311 + -16500i,
    -28002 + -17018i,
    -27684 + -17531i,
    -27357 + -18037i,
    -27020 + -18538i,
    -26674 + -19032i,
    -26320 + -19520i,
    -25956 + -20001i,
    -25583 + -20475i,
    -25202 + -20943i,
    -24812 + -21403i,
    -24414 + -21856i,
    -24008 + -22302i,
    -23593 + -22740i,
    -23170 + -23170i,
    -22740 + -23593i,
    -22302 + -24008i,
    -21856 + -24414i,
    -21403 + -24812i,
    -20943 + -25202i,
    -20475 + -25583i,
    -20001 + -25956i,
    -19520 + -26320i,
    -19032 + -26674i,
    -18538 + -27020i,
    -18037 + -27357i,
    -17531 + -27684i,
    -17018 + -28002i,
    -16500 + -28311i,
    -15976 + -28610i,
    -15447 + -28899i,
    -14912 + -29178i,
    -14373 + -29448i,
    -13828 + -29707i,
    -13279 + -29957i,
    -12725 + -30196i,
    -12167 + -30425i,
    -11605 + -30644i,
    -11039 + -30853i,
    -10469 + -31050i,
    -9896 + -31238i,
    -9319 + -31415i,
    -8740 + -31581i,
    -8157 + -31737i,
    -7571 + -31881i,
    -6983 + -32015i,
    -6393 + -32138i,
    -5800 + -32251i,
    -5205 + -32352i,
    -4609 + -32442i,
    -4011 + -32522i,
    -3412 + -32590i,
    -2811 + -32647i,
    -2210 + -32693i,
    -1608 + -32729i,
    -1005 + -32753i,
    -402 + -32766i,
    201 + -32767i,
    804 + -32758i,
    1407 + -32738i,
    2009 + -32706i,
    2611 + -32664i,
    3212 + -32610i,
    3812 + -32546i,
    4410 + -32470i,
    5007 + -32383i,
    5602 + -32286i,
    6195 + -32177i,
    6787 + -32058i,
    7376 + -31927i,
    7962 + -31786i,
    8546 + -31634i,
    9127 + -31471i,
    9704 + -31298i,
    10279 + -31114i,
    10850 + -30920i,
    11417 + -30715i,
    11980 + -30499i,
    12540 + -30274i,
    13095 + -30038i,
    13646 + -29792i,
    14192 + -29535i,
    14733 + -29269i,
    15269 + -28993i,
    15800 + -28707i,
    16326 + -28411i,
    16846 + -28106i,
    17361 + -27791i,
    17869 + -27467i,
    18372 + -27133i,
    18868 + -26791i,
    19358 + -26439i,
    19841 + -26078i,
    20318 + -25708i,
    20788 + -25330i,
    21251 + -24943i,
    21706 + -24548i,
    22154 + -24144i,
    22595 + -23732i,
    23028 + -23312i,
    23453 + -22884i,
    23870 + -22449i,
    24279 + -22006i,
    24680 + -21555i,
    25073 + -21097i,
    25457 + -20632i,
    25833 + -20160i,
    26199 + -19681i,
    26557 + -19195i,
    26906 + -18703i,
    27246 + -18205i,
    27576 + -17700i,
    27897 + -17190i,
    28209 + -16673i,
    28511 + -16151i,
    28803 + -15624i,
    29086 + -15091i,
    29359 + -14553i,
    29622 + -14010i,
    29875 + -13463i,
    30118 + -12910i,
    30350 + -12354i,
    30572 + -11793i,
    30784 + -11228i,
    30986 + -10660i,
    31177 + -10088i,
    31357 + -9512i,
    31527 + -8933i,
    31686 + -8351i,
    31834 + -7767i,
    31972 + -7180i,
    32099 + -6590i,
    32214 + -5998i,
    32319 + -5404i,
    32413 + -4808i,
    32496 + -4211i,
    32568 + -3612i,
    32629 + -3012i,
    32679 + -2411i,
    32718 + -1809i,
    32746 + -1206i,
    32762 + -603i,
};

#define LOOP_COUNT          1

static void test_fir(void)
{
#ifdef LENGTH_OF_FILTER
#undef LENGTH_OF_FILTER
#endif
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_FILTER        256
#define LENGTH_OF_DATA          80
    uint32_t start_count, end_count;
    size_t size;
    uint8_t *buffer;
    bkfira16x16_handle_t handle;
    int16_t fir_coeff[LENGTH_OF_FILTER];
    int16_t input_data[LENGTH_OF_DATA];
    int16_t output_data[LENGTH_OF_DATA];

    size = bkfira16x16_alloc(LENGTH_OF_FILTER);
    buffer = pvPortMalloc(size);
    for(uint32_t i=0; i<LENGTH_OF_FILTER; i++) {
        fir_coeff[i] = rand();
    }
    handle = bkfira16x16_init(buffer, LENGTH_OF_FILTER, fir_coeff);
    for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input_data[i] = rand();
    }
    for(uint8_t i=0; i<LOOP_COUNT; i++) {
        start_count = xthal_get_ccount();
        bkfira16x16_process(handle, output_data, input_data, LENGTH_OF_DATA);
        end_count = xthal_get_ccount();
        printf("FIR (int16_t M=%d, N=%d): %d cycles.\r\n", LENGTH_OF_FILTER, LENGTH_OF_DATA, end_count - start_count);
    }
    vPortFree(buffer);
}

static void test_firdec(void)
{
#ifdef LENGTH_OF_FILTER
#undef LENGTH_OF_FILTER
#endif
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_FILTER        256
#define LENGTH_OF_DATA          1024
#define DEC_FACTOR              3
    uint32_t start_count, end_count;
    size_t size;
    uint8_t *buffer;
    bkfira16x16_handle_t handle;
    int16_t input_data[LENGTH_OF_DATA];
    int16_t output_data[(LENGTH_OF_DATA+DEC_FACTOR-1)/DEC_FACTOR];
    int16_t *_fir_coeff, *__fir_coeff;

    size = firdec16x16_alloc(DEC_FACTOR, LENGTH_OF_FILTER);
    buffer = pvPortMalloc(size);
    _fir_coeff = pvPortMalloc(LENGTH_OF_FILTER*sizeof(int16_t) + 7);
    {
        __fir_coeff = (void *)(((uint32_t)_fir_coeff + 7) & (~0x07));
        for(uint32_t i=0; i<LENGTH_OF_FILTER; i++) {
            __fir_coeff[i] = rand();
        }
        handle = firdec16x16_init(buffer, DEC_FACTOR, LENGTH_OF_FILTER, __fir_coeff);
    }
    for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input_data[i] = rand();
    }

    int16_t *_input_data, *__input_data;
    _input_data = pvPortMalloc(LENGTH_OF_DATA*sizeof(int16_t) + 7);
    __input_data = (void *)(((uint32_t)_input_data + 7) & (~0x07));
    for(uint8_t i=0; i<LOOP_COUNT; i++) {
        start_count = xthal_get_ccount();
        {
            for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
                __input_data[i] = input_data[i];
            }
            firdec16x16_process(handle, output_data, __input_data, LENGTH_OF_DATA);
        }
        end_count = xthal_get_ccount();

        printf("FIRDEC (int16_t D=%d, M=%d, N=%d): %d cycles.\r\n", DEC_FACTOR, LENGTH_OF_FILTER, LENGTH_OF_DATA, end_count - start_count);
    }
    vPortFree(_fir_coeff);
    vPortFree(_input_data);
    vPortFree(buffer);
}

static void test_firinterp(void)
{
#ifdef LENGTH_OF_FILTER
#undef LENGTH_OF_FILTER
#endif
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_FILTER        256
#define LENGTH_OF_DATA          1024
#define INTERP_FACTOR           3
    uint32_t start_count, end_count;
    size_t size;
    uint8_t *buffer;
    bkfira16x16_handle_t handle;
    int16_t input_data[LENGTH_OF_DATA];
    int16_t output_data[LENGTH_OF_DATA * INTERP_FACTOR];
    int16_t *_fir_coeff, *__fir_coeff;

    size = firinterp16x16_alloc(INTERP_FACTOR, LENGTH_OF_FILTER);
    buffer = pvPortMalloc(size);
    _fir_coeff = pvPortMalloc(LENGTH_OF_FILTER*sizeof(int16_t) + 7);
    {
        __fir_coeff = (void *)(((uint32_t)_fir_coeff + 7) & (~0x07));
        for(uint32_t i=0; i<LENGTH_OF_FILTER; i++) {
            __fir_coeff[i] = rand();
        }
        handle = firinterp16x16_init(buffer, INTERP_FACTOR, LENGTH_OF_FILTER, __fir_coeff);
    }
    for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input_data[i] = rand();
    }

    int16_t *_input_data, *__input_data;
    _input_data = pvPortMalloc(LENGTH_OF_DATA*sizeof(int16_t) + 7);
    __input_data = (void *)(((uint32_t)_input_data + 7) & (~0x07));
    for(uint8_t i=0; i<LOOP_COUNT; i++) {
        start_count = xthal_get_ccount();
        {
            for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
                __input_data[i] = input_data[i];
            }
            firinterp16x16_process(handle, output_data, __input_data, LENGTH_OF_DATA);
        }
        end_count = xthal_get_ccount();

        printf("FIRINTERP (int16_t D=%d, M=%d, N=%d): %d cycles.\r\n", INTERP_FACTOR, LENGTH_OF_FILTER, LENGTH_OF_DATA, end_count - start_count);
    }
    vPortFree(_fir_coeff);
    vPortFree(_input_data);
    vPortFree(buffer);
}

void test_fft(void)
{
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_DATA          1024
    uint32_t start_count, end_count;
    complex_fract16 output[LENGTH_OF_DATA], input[LENGTH_OF_DATA];
    complex_fract16 *_output, *_input;
    complex_fract16 *__output, *__input;
    _output = pvPortMalloc(sizeof(complex_fract16) * LENGTH_OF_DATA + 7);
    _input = pvPortMalloc(sizeof(complex_fract16) * LENGTH_OF_DATA + 7);
    __input = (void *)(((uint32_t)_input + 7) & (~0x07));
    __output = (void *)(((uint32_t)_output + 7) & (~0x07));

    for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input[i].s.im = rand();
        input[i].s.re = rand();
    }

    for(uint8_t i=0; i<LOOP_COUNT; i++) {
        start_count = xthal_get_ccount();
        memcpy((void *)&__input[0], (void *)&input[0], sizeof(complex_fract16) * LENGTH_OF_DATA);
        fft_cplx16x16_ie(__output, __input, twiddle, 1, 1024, 2);
        memcpy((void *)&output[0], (void *)&__output[0], sizeof(complex_fract16) * LENGTH_OF_DATA);
        end_count = xthal_get_ccount();

        printf("FFT (complex int16_t N=%d): %d cycles.\r\n", LENGTH_OF_DATA, end_count - start_count);
    }

    vPortFree(_output);
    vPortFree(_input);
}

void test_line_conv(void)
{
#define LINE_CONV_M         80
#define LINE_CONV_N         256
    uint32_t start_count, end_count;
    int16_t x[LINE_CONV_N], y[LINE_CONV_M], r[LINE_CONV_M+LINE_CONV_N-1];
    uint32_t scratch_size = FIR_LCONVOLA16X16_SCRATCH_SIZE(LINE_CONV_N, LINE_CONV_M);
    void *scratch = pvPortMalloc(scratch_size+7);
    void *_scratch = (void *)(((uint32_t)scratch + 7) & (~0x07));

    for(uint8_t i=0; i<LOOP_COUNT; i++) {
        start_count = xthal_get_ccount();
        fir_lconvola16x16(_scratch, r, x, y, LINE_CONV_N, LINE_CONV_M);
        end_count = xthal_get_ccount();

        printf("LINE CONV (M=%d N=%d): %d cycles.\r\n", LINE_CONV_M, LINE_CONV_N, end_count - start_count);
    }

    vPortFree(scratch);
}

void test_log(void)
{
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_DATA          200
    int16_t input[LENGTH_OF_DATA];
    int32_t output[LENGTH_OF_DATA];
    uint32_t start_count, end_count;
    int32_t *input_tmp, *output_tmp;

    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input[i] = rand();
    }

    start_count = xthal_get_ccount();
    input_tmp = (void *)pvPortMalloc(sizeof(int32_t) * LENGTH_OF_DATA);
    output_tmp = (void *)pvPortMalloc(sizeof(int32_t) * LENGTH_OF_DATA);
    for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input_tmp[i] = (input[i] & 0x7fff);
        if (input[i] & 0x8000) {
            input_tmp[i] |= 0x80000000;
        }
    }
    vec_log10_32x32(output_tmp, input_tmp, LENGTH_OF_DATA);
    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        output[i] = (output_tmp[i]>>10) & 0x7fff;
        if (output_tmp[i] & 0x80000000) {
            output[i] |= 0xffff8000;
        }
    }
    vPortFree(input_tmp);
    vPortFree(output_tmp);
    end_count = xthal_get_ccount();

    printf("LOG 10 (N=%d): %d cycles.\r\n", LENGTH_OF_DATA, end_count - start_count);
}

void test_sqrt16(void)
{
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_DATA          200
    int16_t input[LENGTH_OF_DATA];
    int16_t output[LENGTH_OF_DATA];
    uint32_t start_count, end_count;

    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input[i] = rand();
    }

    start_count = xthal_get_ccount();
    vec_sqrt16x16(output, input, LENGTH_OF_DATA);
    end_count = xthal_get_ccount();

    printf("SQRT int16_t (N=%d): %d cycles.\r\n", LENGTH_OF_DATA, end_count - start_count);
}

void test_sqrt32(void)
{
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_DATA          200
    uint32_t input[LENGTH_OF_DATA];
    uint16_t output[LENGTH_OF_DATA];
    uint32_t *output_tmp, *input_tmp;
    uint32_t start_count, end_count;

    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
       input[i] = rand();
    }

    /*
     * A: input, B: output of vec_sqrt32x32
     * sqrt((A>>1)/0x80000000) = B / 0x80000000
     * sqrt(A) = B / 0x80000000 * 0x10000 = B >> 15
     */
    start_count = xthal_get_ccount();
    output_tmp = pvPortMalloc(sizeof(uint32_t) * LENGTH_OF_DATA);
    input_tmp = pvPortMalloc(sizeof(uint32_t) * LENGTH_OF_DATA);
    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input_tmp[i] = input[i] >> 1;
    }
    vec_sqrt32x32((int32_t *)output_tmp, (const int32_t *)input_tmp, LENGTH_OF_DATA);
    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        output[i] = output_tmp[i] >> 15;
    }
    vPortFree(output_tmp);
    vPortFree(input_tmp);
    end_count = xthal_get_ccount();

//    for(uint32_t i=0; i<LENGTH_OF_DATA; i++) {
//        printf("%d, %d\r\n", input[i], output[i]);
//    }

    printf("SQRT uint32_t (N=%d): %d cycles.\r\n", LENGTH_OF_DATA, end_count - start_count);
}

void test_arctan(void)
{
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_DATA          200
    int16_t y[LENGTH_OF_DATA], x[LENGTH_OF_DATA];
    int16_t r[LENGTH_OF_DATA];
    f24 *y_tmp, *x_tmp, *r_tmp;
    uint32_t start_count, end_count;

    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
       y[i] = rand();
    }
    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
       x[i] = rand();
    }

    start_count = xthal_get_ccount();
    y_tmp = pvPortMalloc(sizeof(f24) * LENGTH_OF_DATA);
    x_tmp = pvPortMalloc(sizeof(f24) * LENGTH_OF_DATA);
    r_tmp = pvPortMalloc(sizeof(f24) * LENGTH_OF_DATA);
    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        y_tmp[i] = y[i]<<16;
        x_tmp[i] = x[i]<<16;
    }
    vec_atan2_24x24(r_tmp, y_tmp, x_tmp, LENGTH_OF_DATA);
    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        r[i] = r_tmp[i] >> 16;
    }
    vPortFree(y_tmp);
    vPortFree(x_tmp);
    vPortFree(r_tmp);
    end_count = xthal_get_ccount();

//    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
//        printf("0x%08x, 0x%08x, 0x%08x\r\n", y[i], x[i], r[i]);
//    }

    printf("ARCTAN int16_t (N=%d): %d cycles.\r\n", LENGTH_OF_DATA, end_count - start_count);
}

void test_iir(void)
{
#ifdef LENGTH_OF_DATA
#undef LENGTH_OF_DATA
#endif
#define LENGTH_OF_DATA          256
#ifdef LENGTH_OF_M
#undef LENGTH_OF_M
#endif
#define LENGTH_OF_M          8

    size_t size = bqriir16x16_df2_alloc(LENGTH_OF_M);
    void *objmem = pvPortMalloc(size);
    int16_t coef_sos[LENGTH_OF_M][5];
    int16_t coef_g[LENGTH_OF_M];
    int16_t input[LENGTH_OF_DATA];
    int16_t output[LENGTH_OF_DATA];
    void *s, *_s;
    uint32_t start_count, end_count;

    for (uint32_t i=0; i<LENGTH_OF_M; i++) {
        coef_sos[i][0] = rand();
        coef_sos[i][1] = rand();
        coef_sos[i][2] = rand();
        coef_sos[i][3] = rand();
        coef_sos[i][4] = rand();
        coef_g[i] = 0x7fff;
    }

    for (uint32_t i=0; i<LENGTH_OF_DATA; i++) {
        input[i] = rand();
    }

    bqriir16x16_df2_handle_t handle = bqriir16x16_df2_init(objmem, LENGTH_OF_M, &coef_sos[0][0], &coef_g[0], 1);
    s = pvPortMalloc(BQRIIR16X16_DF2_SCRATCH_SIZE(LENGTH_OF_DATA, LENGTH_OF_M) + 7);
    _s = (void *)(((uint32_t)s + 7) & (~0x07));
    for (uint32_t i=0; i<LOOP_COUNT; i++) {
        start_count = xthal_get_ccount();
        bqriir16x16_df2(handle, _s, output, input, LENGTH_OF_DATA);
        end_count = xthal_get_ccount();

        printf("IIR int16_t (N=%d, M=%d): %d cycles.\r\n", LENGTH_OF_DATA, LENGTH_OF_M, end_count - start_count);
    }
    vPortFree(s);
    vPortFree(objmem);
}

__RAM_CODE void main_dsp(void)
{
    printf("%s %s\r\n", __DATE__, __TIME__);
    test_fir();
    test_firdec();
    test_firinterp();
    test_iir();
    test_fft();
    test_arctan();
    test_line_conv();
    test_log();
    test_sqrt16();
    test_sqrt32();
}
