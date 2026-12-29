// Generated from the original code by the drafting tool described in docs/reconstruction.md ("Later missions"), then
// compared with MAME state by state.
// Which routine an address names: object states, animation callbacks (script opcode 0x14) and the functions camera
// scripts call (command 0x20).
#include "campaign_actor.h"

namespace mslug2::recomp {

bool is_campaign_actor(std::uint32_t handler) noexcept {
    switch (handler) {
    case 0x0023B0U:
    case 0x004F5EU: case 0x0054D6U: case 0x00550EU: case 0x005B04U: case 0x005B5AU: case 0x005BB0U: case 0x005C62U: case 0x005F6CU:
    case 0x005FA4U: case 0x005FD4U: case 0x005FE4U: case 0x006008U: case 0x006034U: case 0x006044U: case 0x006058U: case 0x0060C6U:
    case 0x008598U: case 0x0085DAU: case 0x0085F0U: case 0x00865AU: case 0x0086E8U: case 0x0086FEU: case 0x008764U: case 0x0087F6U:
    case 0x008814U: case 0x00881CU: case 0x008824U: case 0x008830U: case 0x00889EU: case 0x0088E2U: case 0x0088F8U: case 0x008962U:
    case 0x008A20U: case 0x008A6CU: case 0x008B0AU: case 0x008B18U: case 0x008B4AU: case 0x008B86U: case 0x00A088U: case 0x00A128U:
    case 0x00A168U: case 0x00A20AU: case 0x00A242U: case 0x00A256U: case 0x00A374U: case 0x00A3CCU: case 0x00A442U: case 0x00A48CU:
    case 0x00A4C6U: case 0x00A4D2U: case 0x00A4FAU: case 0x00A5B2U: case 0x00A5D8U: case 0x00A616U: case 0x00A652U: case 0x00A66AU:
    case 0x00A6AEU: case 0x00A6EEU: case 0x00ADD2U: case 0x00CD08U: case 0x00CD82U: case 0x00CDCAU: case 0x00CDFCU: case 0x00CE20U:
    case 0x00D1B8U: case 0x00D556U: case 0x00D576U: case 0x00D58EU: case 0x00D872U: case 0x00D8E0U: case 0x00D9B6U: case 0x00DA6EU:
    case 0x00DABAU: case 0x00DB06U: case 0x00DB64U: case 0x00DE7AU: case 0x00DF00U: case 0x00E032U: case 0x00E078U: case 0x00E682U:
    case 0x00E6AAU: case 0x00E6C2U: case 0x00E6EAU: case 0x00E742U: case 0x00E75EU: case 0x00E780U: case 0x00E7A8U: case 0x00E7D6U:
    case 0x00E7F8U: case 0x00E81CU: case 0x00E83EU: case 0x00E852U: case 0x00E85CU: case 0x00E890U: case 0x00E8BCU: case 0x00E8DCU:
    case 0x00E91AU: case 0x00E9CEU: case 0x00EA12U: case 0x00EA34U: case 0x00EA3EU: case 0x00EA72U: case 0x00EAB2U: case 0x00EAD4U:
    case 0x00EAEAU: case 0x00EB0CU: case 0x00EB84U: case 0x00EB94U: case 0x00EBACU: case 0x00EBC4U: case 0x00EBFEU: case 0x00EC16U:
    case 0x00EC2EU: case 0x00EC68U: case 0x00EC9CU: case 0x00ECBEU: case 0x00ECE2U: case 0x00ED04U: case 0x00ED1CU: case 0x00ED34U:
    case 0x00ED6EU: case 0x00ED86U: case 0x00ED9EU: case 0x00EDD8U: case 0x00EDFAU: case 0x00EE1CU: case 0x00EE50U: case 0x00EE84U:
    case 0x00EEC0U: case 0x00EEDCU: case 0x00EF02U: case 0x00EF1AU: case 0x00EF32U: case 0x00EF7CU: case 0x00EF94U: case 0x00EFACU:
    case 0x00EFC6U: case 0x00EFEAU: case 0x00F008U: case 0x00F02AU: case 0x00F04EU: case 0x00F070U: case 0x00F088U: case 0x00F0A0U:
    case 0x00F0DEU: case 0x00F0F6U: case 0x00F10EU: case 0x00F14CU: case 0x00F180U: case 0x00F19CU: case 0x00F1C4U: case 0x00F1DAU:
    case 0x00F1F2U: case 0x00F22AU: case 0x00F246U: case 0x00F27CU: case 0x00F292U: case 0x00F2B4U: case 0x00F2DCU: case 0x00F304U:
    case 0x00F32CU: case 0x00F354U: case 0x00F398U: case 0x011048U: case 0x0110B0U: case 0x0110C4U: case 0x01116CU: case 0x0111A0U:
    case 0x0111B6U: case 0x0111E4U: case 0x01121EU: case 0x011292U: case 0x011348U: case 0x011370U: case 0x0113A2U: case 0x0113B2U:
    case 0x01141EU: case 0x0114CCU: case 0x0114FEU: case 0x011556U: case 0x011592U: case 0x0115B6U: case 0x011604U: case 0x011678U:
    case 0x011768U: case 0x0117D4U: case 0x01186CU: case 0x011900U: case 0x011AD6U: case 0x011B44U: case 0x011C4AU: case 0x011CA2U:
    case 0x011CC8U: case 0x011D18U: case 0x011D54U: case 0x011DBAU: case 0x011E20U: case 0x011E60U: case 0x011ED6U: case 0x011F30U:
    case 0x011F82U: case 0x011FFCU: case 0x012084U: case 0x012088U: case 0x012192U: case 0x012368U: case 0x012392U: case 0x0123AAU:
    case 0x0123D4U: case 0x0123DCU: case 0x012400U: case 0x012428U: case 0x012450U: case 0x01249AU: case 0x012518U: case 0x01252CU:
    case 0x012540U: case 0x01256EU: case 0x012582U: case 0x0125BCU: case 0x0125EAU: case 0x012602U: case 0x01261AU: case 0x012632U:
    case 0x01264AU: case 0x012810U: case 0x012868U: case 0x0144C0U: case 0x0144E0U: case 0x0144F8U: case 0x014560U: case 0x014596U:
    case 0x0145CEU: case 0x0149E0U: case 0x015854U: case 0x015A48U: case 0x015D0AU: case 0x015D1CU: case 0x015D78U: case 0x015D8EU:
    case 0x015DB2U: case 0x015E0CU: case 0x015E54U: case 0x015E72U: case 0x015E84U: case 0x015E8CU: case 0x015EDEU: case 0x015F42U:
    case 0x01600EU: case 0x01606CU: case 0x016146U: case 0x016192U: case 0x0161E0U: case 0x01623EU: case 0x0162DEU: case 0x01632AU:
    case 0x01637CU: case 0x01639CU: case 0x0163DEU: case 0x016416U: case 0x01645CU: case 0x016472U: case 0x0164C2U: case 0x0164E2U:
    case 0x016524U: case 0x01654EU: case 0x016594U: case 0x0165B4U: case 0x016608U: case 0x016660U: case 0x0166FCU: case 0x0167BEU:
    case 0x01685CU: case 0x0168DAU: case 0x0168FCU: case 0x016976U: case 0x0169B0U: case 0x016A68U: case 0x016AAAU: case 0x016AF4U:
    case 0x016BC4U: case 0x016CBCU: case 0x016D3AU: case 0x016D5CU: case 0x016E1AU: case 0x016E54U: case 0x016F92U: case 0x016FD4U:
    case 0x01708AU: case 0x0170F0U: case 0x01712CU: case 0x017188U: case 0x0171B4U: case 0x0171D6U: case 0x01722AU: case 0x017292U:
    case 0x0172ECU: case 0x017342U: case 0x017398U: case 0x01741EU: case 0x01745CU: case 0x0174A8U: case 0x01750AU: case 0x01757EU:
    case 0x01760EU: case 0x017624U: case 0x017652U: case 0x01766CU: case 0x0176D0U: case 0x01770AU: case 0x01773EU: case 0x017744U:
    case 0x017772U: case 0x017788U: case 0x017796U: case 0x0177CAU: case 0x0177ECU: case 0x01781AU: case 0x017830U: case 0x017866U:
    case 0x0178C8U: case 0x017E4AU: case 0x017EDAU: case 0x017F30U: case 0x017F7CU: case 0x017F94U: case 0x017FB6U: case 0x017FE2U:
    case 0x0181E0U: case 0x01821CU: case 0x018234U: case 0x0182FCU: case 0x0183E4U: case 0x01840EU: case 0x01843EU: case 0x01850CU:
    case 0x018572U: case 0x018626U: case 0x0186A6U: case 0x018766U: case 0x01879CU: case 0x0187B4U: case 0x018804U: case 0x018820U:
    case 0x01886CU: case 0x0188A8U: case 0x0188E4U: case 0x01891CU: case 0x018958U: case 0x018990U: case 0x0189CCU: case 0x018A74U:
    case 0x018ACAU: case 0x01D7A2U: case 0x01D7D0U: case 0x01D7EEU: case 0x01D806U: case 0x01D834U: case 0x01D852U: case 0x01D86AU:
    case 0x01D898U: case 0x01D8FAU: case 0x01D938U: case 0x01D9B0U: case 0x01D9DCU: case 0x01D9F6U: case 0x01DA1CU: case 0x01DA28U:
    case 0x01DA54U: case 0x01DA6EU: case 0x01DA94U: case 0x01DAA0U: case 0x01DACCU: case 0x01DAE6U: case 0x01DB0CU: case 0x01DB18U:
    case 0x01DB44U: case 0x01DB66U: case 0x01DB8CU: case 0x01DBBEU: case 0x01DC60U: case 0x01DC82U: case 0x01DC96U: case 0x01DCA0U:
    case 0x01DCD0U: case 0x01DCEEU: case 0x01DD18U: case 0x01DD7AU: case 0x01DDDAU: case 0x01DE40U: case 0x01DE94U: case 0x01DEC6U:
    case 0x01DEFCU: case 0x01DF4AU: case 0x01DF62U: case 0x01DF9AU: case 0x01DFC2U: case 0x01DFFCU: case 0x01E018U: case 0x01E392U:
    case 0x01E3BAU: case 0x01E3D0U: case 0x01E448U: case 0x01E480U: case 0x01E49CU: case 0x01E4C0U: case 0x01E4DCU: case 0x01E4FCU:
    case 0x01E512U: case 0x01E56EU: case 0x01E584U: case 0x01E5A4U: case 0x01E5BAU: case 0x01E624U: case 0x01E654U: case 0x01E6DAU:
    case 0x01E712U: case 0x01E730U: case 0x01E772U: case 0x01E7B0U: case 0x01E7F2U: case 0x01E826U: case 0x01E87AU: case 0x01E89CU:
    case 0x01E8CEU: case 0x01E906U: case 0x01E95CU: case 0x01E970U: case 0x01E9A0U: case 0x01E9CCU: case 0x01EA3AU: case 0x01EA50U:
    case 0x01EA7CU: case 0x01EA9EU: case 0x01EACEU: case 0x01EB10U: case 0x01EB40U: case 0x01EB82U: case 0x01EBDCU: case 0x01EC1EU:
    case 0x01EC58U: case 0x01EC88U: case 0x01EC9EU: case 0x01ECBAU: case 0x01ECF0U: case 0x01F244U: case 0x01F29CU: case 0x01F342U:
    case 0x01F352U: case 0x01F3BEU: case 0x01F3CAU: case 0x01F404U: case 0x01F416U: case 0x01F462U: case 0x01F484U: case 0x01F490U:
    case 0x01F4AEU: case 0x01F4BAU: case 0x01F4C6U: case 0x01F4D2U: case 0x01F4DEU: case 0x01F4EAU: case 0x01F4F6U: case 0x01F502U:
    case 0x01F50EU: case 0x01F51AU: case 0x01F526U: case 0x01F532U: case 0x01F53EU: case 0x01F54AU: case 0x01F556U: case 0x01F562U:
    case 0x01F56EU: case 0x01F57AU: case 0x01F586U: case 0x01F592U: case 0x01F59EU: case 0x01F5AAU: case 0x01F5B6U: case 0x01F5C2U:
    case 0x01F5CEU: case 0x01F5DAU: case 0x01F5E6U: case 0x01F5F2U: case 0x01F5FEU: case 0x01F60AU: case 0x01F616U: case 0x01F622U:
    case 0x01F62EU: case 0x01F6D0U: case 0x01F77AU: case 0x01F7FEU: case 0x023114U: case 0x0231AEU: case 0x0231D8U: case 0x0231ECU:
    case 0x023210U: case 0x023230U: case 0x023268U: case 0x02326EU: case 0x02328AU: case 0x023290U: case 0x0232A6U: case 0x0232B0U:
    case 0x0232C6U: case 0x0232ECU: case 0x023318U: case 0x023336U: case 0x02335EU: case 0x02337CU: case 0x02339CU: case 0x0233BEU:
    case 0x0233D0U: case 0x0233ECU: case 0x023410U: case 0x02344EU: case 0x02348CU: case 0x02349CU: case 0x0234AEU: case 0x0234C4U:
    case 0x0234E8U: case 0x023568U: case 0x0235A6U: case 0x0235B6U: case 0x0235C8U: case 0x0235E4U: case 0x023610U: case 0x02362EU:
    case 0x023652U: case 0x023690U: case 0x0236CAU: case 0x0236DAU: case 0x0237CAU: case 0x0238B6U: case 0x0238C0U: case 0x0238D6U:
    case 0x023902U: case 0x023934U: case 0x023948U: case 0x023970U: case 0x023978U: case 0x023980U: case 0x0239FAU: case 0x023AFEU:
    case 0x023B42U: case 0x023B48U: case 0x023B74U: case 0x023B7AU: case 0x023BD8U: case 0x023C64U: case 0x023CB2U: case 0x023CECU:
    case 0x023D5AU: case 0x023D94U: case 0x023DB0U: case 0x023DCEU: case 0x023E60U: case 0x023F8AU: case 0x023F94U: case 0x023FB0U:
    case 0x024014U: case 0x024062U: case 0x024082U: case 0x0240C2U: case 0x024102U: case 0x02416AU: case 0x024196U: case 0x0241ACU:
    case 0x024254U: case 0x024266U: case 0x0242CAU: case 0x0242F2U: case 0x024306U: case 0x02431AU: case 0x024364U: case 0x024382U:
    case 0x0243C6U: case 0x02440CU: case 0x024426U: case 0x024498U: case 0x0244F2U: case 0x024520U: case 0x024586U: case 0x0245ACU:
    case 0x0245CEU: case 0x02461EU: case 0x0264A4U: case 0x0264B8U: case 0x0264CCU: case 0x0265A4U: case 0x0265CAU: case 0x02662EU:
    case 0x026690U: case 0x0266B2U: case 0x026706U: case 0x026754U: case 0x026782U: case 0x0267EAU: case 0x026816U: case 0x02681CU:
    case 0x026878U: case 0x0268C2U: case 0x0268E4U: case 0x0268FEU: case 0x026914U: case 0x026968U: case 0x0269F4U: case 0x026A12U:
    case 0x026A3EU: case 0x026A6AU: case 0x026AB6U: case 0x026AEAU: case 0x026B04U: case 0x026B2CU: case 0x026B62U: case 0x026BD8U:
    case 0x026BE0U: case 0x026BE8U: case 0x026C52U: case 0x026C9CU: case 0x026CD2U: case 0x026CEAU: case 0x026D76U: case 0x026D8EU:
    case 0x026DAAU: case 0x026DC2U: case 0x026E20U: case 0x026E38U: case 0x026E96U: case 0x026F22U: case 0x026F78U: case 0x026FEAU:
    case 0x02707CU: case 0x027098U: case 0x0270ACU: case 0x0270F4U: case 0x02712EU: case 0x027166U: case 0x027194U: case 0x0271C8U:
    case 0x0283A6U: case 0x0283C0U: case 0x0283DAU: case 0x0283F4U: case 0x02840EU: case 0x028428U: case 0x02855EU: case 0x0285A2U:
    case 0x0285C2U: case 0x028682U: case 0x0286D6U: case 0x028720U: case 0x028754U: case 0x02875AU: case 0x02877AU: case 0x0287FEU:
    case 0x02884EU: case 0x028870U: case 0x0288CAU: case 0x0288E6U: case 0x0288F6U: case 0x02898AU: case 0x0289D8U: case 0x028A3CU:
    case 0x028A54U: case 0x028A94U: case 0x028AD0U: case 0x028B1EU: case 0x028B58U: case 0x028BA0U: case 0x028BFEU: case 0x028C36U:
    case 0x028C66U: case 0x028D08U: case 0x028D10U: case 0x028D18U: case 0x028D56U: case 0x028E18U: case 0x028E24U: case 0x028E58U:
    case 0x028E6EU: case 0x028EBAU: case 0x028EE6U: case 0x028EFCU: case 0x028F1CU: case 0x028F3EU: case 0x028F6AU: case 0x028FBEU:
    case 0x028FDCU: case 0x028FF0U: case 0x029026U: case 0x02903EU: case 0x029072U: case 0x0290B2U: case 0x0290C6U: case 0x02913AU:
    case 0x029150U: case 0x02919AU: case 0x02A9D2U: case 0x02A9E8U: case 0x02AAF6U: case 0x02AB88U: case 0x02ABCAU: case 0x02AC3AU:
    case 0x02AC90U: case 0x02ACFAU: case 0x02AD3CU: case 0x02ADBEU: case 0x02AE14U: case 0x02AE24U: case 0x02AEF4U: case 0x02AF20U:
    case 0x02AFCEU: case 0x02B01EU: case 0x02B0B8U: case 0x02B61AU: case 0x02B624U: case 0x02B630U: case 0x02B6B8U: case 0x02B718U:
    case 0x02B746U: case 0x02B75CU: case 0x02B774U: case 0x02B79AU: case 0x02B7EAU: case 0x02B804U: case 0x02B814U: case 0x02B83AU:
    case 0x02B8C4U: case 0x02B8F0U: case 0x02B92AU: case 0x02B96AU: case 0x02B97AU: case 0x02BA34U: case 0x02BA5AU: case 0x02BA8AU:
    case 0x02BADCU: case 0x02BB36U: case 0x02BB7AU: case 0x02BB94U: case 0x02BBB6U: case 0x02BBECU: case 0x02BC04U: case 0x02C4BAU:
    case 0x02C582U: case 0x02C5F6U: case 0x02C654U: case 0x02C6A4U: case 0x02C6D8U: case 0x02C7C0U: case 0x02C7CEU: case 0x02C7D6U:
    case 0x02C80EU: case 0x02C836U: case 0x02C8BAU: case 0x02C908U: case 0x02C93AU: case 0x02C964U: case 0x02C9D2U: case 0x02C9F4U:
    case 0x02CA14U: case 0x02CA22U: case 0x02CA34U: case 0x02CA72U: case 0x02CAE4U: case 0x02CB1EU: case 0x02CB54U: case 0x02CB62U:
    case 0x02CB8AU: case 0x02CB9EU: case 0x02CBB2U: case 0x02CBD6U: case 0x02CBDEU: case 0x02D650U: case 0x02D656U: case 0x02D69EU:
    case 0x02D6A4U: case 0x02D6D8U: case 0x02D6DEU: case 0x02D6ECU: case 0x02D6F2U: case 0x02D7D8U: case 0x02D81AU: case 0x02D86AU:
    case 0x02D8F2U: case 0x02D924U: case 0x02D93EU: case 0x02D992U: case 0x02D9B4U: case 0x02D9F8U: case 0x02DA1AU: case 0x02DA90U:
    case 0x02DACCU: case 0x02DAF8U: case 0x02DBACU: case 0x02DC16U: case 0x02DC2CU: case 0x02DC48U: case 0x02DCD6U: case 0x02DD42U:
    case 0x02DD5AU: case 0x02DD68U: case 0x02DD94U: case 0x02DDBEU: case 0x02DDCAU: case 0x02DDD2U: case 0x02DDDAU: case 0x02DE00U:
    case 0x02DEE8U: case 0x02DF14U: case 0x02DF9CU: case 0x02DFC6U: case 0x02DFF0U: case 0x02E01CU: case 0x02E056U: case 0x02E096U:
    case 0x02E0B6U: case 0x02E0E8U: case 0x02E124U: case 0x02E164U: case 0x02E192U: case 0x02E21AU: case 0x02E254U: case 0x02E26EU:
    case 0x02E29CU: case 0x02E2E2U: case 0x02E2FEU: case 0x02E32AU: case 0x02E348U: case 0x02E390U: case 0x02E398U: case 0x02E3B4U:
    case 0x02E44AU: case 0x02E4ECU: case 0x02E4F8U: case 0x02E504U: case 0x02E510U: case 0x02E5B8U: case 0x02E654U: case 0x02E668U:
    case 0x02E67CU: case 0x02E690U: case 0x02E6C0U: case 0x02E6D8U: case 0x02E704U: case 0x02E730U: case 0x02E7ACU: case 0x02E7D8U:
    case 0x02E7FAU: case 0x02E822U: case 0x02E840U: case 0x02E8B2U: case 0x02FD62U: case 0x02FD70U: case 0x02FDB2U: case 0x02FDC6U:
    case 0x02FDD4U: case 0x02FDE2U: case 0x02FDEAU: case 0x02FDF2U: case 0x02FE24U: case 0x02FE58U: case 0x02FEA4U: case 0x02FEE2U:
    case 0x02FF20U: case 0x02FF3CU: case 0x02FF74U: case 0x02FFA0U: case 0x02FFD4U: case 0x02FFF0U: case 0x030004U: case 0x03005EU:
    case 0x0300CCU: case 0x030122U: case 0x030152U: case 0x030176U: case 0x030192U: case 0x0301ECU: case 0x03023CU: case 0x03027EU:
    case 0x0302AEU: case 0x0302E2U: case 0x030312U: case 0x030334U: case 0x03034CU: case 0x0303A6U: case 0x0304D6U: case 0x030508U:
    case 0x030512U: case 0x030540U: case 0x0305A8U: case 0x030600U: case 0x030656U: case 0x0306A2U: case 0x0306C8U: case 0x0306FEU:
    case 0x030734U: case 0x030756U: case 0x030772U: case 0x03078CU: case 0x0307E6U: case 0x03082CU: case 0x030888U: case 0x030926U:
    case 0x030988U: case 0x0309BEU: case 0x030A22U: case 0x030A4CU: case 0x030A88U: case 0x030B1EU: case 0x030B5EU: case 0x030BBCU:
    case 0x030C5AU: case 0x030CF8U: case 0x030D40U: case 0x030DCAU: case 0x030E30U: case 0x030E7CU: case 0x030EEEU: case 0x030F42U:
    case 0x030F4AU: case 0x030F52U: case 0x030F5AU: case 0x030F70U: case 0x030FB6U: case 0x030FCEU: case 0x031074U: case 0x031100U:
    case 0x031140U: case 0x0335CEU: case 0x0335DCU: case 0x03368CU: case 0x0336F6U: case 0x03376EU: case 0x033816U: case 0x03392EU:
    case 0x0339D2U: case 0x033A0EU: case 0x033AAAU: case 0x033AFAU: case 0x033B66U: case 0x033B82U: case 0x033B92U: case 0x033C0CU:
    case 0x033C58U: case 0x033CC6U: case 0x033CE2U: case 0x033D24U: case 0x033DBCU: case 0x033E04U: case 0x033EA4U: case 0x033F2AU:
    case 0x033F6EU: case 0x033F92U: case 0x033FAEU: case 0x033FC4U: case 0x033FCCU: case 0x033FD4U: case 0x033FDCU: case 0x034058U:
    case 0x034154U: case 0x0341F6U: case 0x03434CU: case 0x0343E6U: case 0x03454EU: case 0x034678U: case 0x034794U: case 0x0347F8U:
    case 0x034802U: case 0x034818U: case 0x03485EU: case 0x034876U: case 0x034904U: case 0x039FDEU: case 0x039FF2U: case 0x03A006U:
    case 0x03A01AU: case 0x03A02EU: case 0x03A042U: case 0x03A0EAU: case 0x03A276U: case 0x03A29CU: case 0x03A2FEU: case 0x03A32CU:
    case 0x03A3AAU: case 0x03A3DEU: case 0x03A44EU: case 0x03A494U: case 0x03A504U: case 0x03A566U: case 0x03A594U: case 0x03A5D8U:
    case 0x03A600U: case 0x03A646U: case 0x03A66CU: case 0x03A692U: case 0x03A6CAU: case 0x03A6FCU: case 0x03A722U: case 0x03A770U:
    case 0x03A796U: case 0x03A7BEU: case 0x03A7DCU: case 0x03A7F8U: case 0x03ABACU: case 0x03ABD2U: case 0x03ABEAU: case 0x03AC18U:
    case 0x03AC70U: case 0x03AC8EU: case 0x03ACB4U: case 0x03ACC2U: case 0x03AD08U: case 0x03AD30U: case 0x03AD4EU: case 0x03AD6AU:
    case 0x03AD90U: case 0x03ADBEU: case 0x03AE1EU: case 0x03AE56U: case 0x03AE94U: case 0x03AEBAU: case 0x03AEF2U: case 0x03AF0AU:
    case 0x03AF38U: case 0x03AF90U: case 0x03AFB6U: case 0x03AFFEU: case 0x03B024U: case 0x03B04AU: case 0x03B082U: case 0x03B0B6U:
    case 0x03B0CCU: case 0x03B124U: case 0x03B14AU: case 0x03B170U: case 0x03B196U: case 0x03B1C0U: case 0x03B1F2U: case 0x03B1F8U:
    case 0x03B206U: case 0x03B25CU: case 0x03B284U: case 0x03B2A0U: case 0x03B2CCU: case 0x03B328U: case 0x03B38CU: case 0x03B3A4U:
    case 0x03B3B2U: case 0x03B43AU: case 0x03B466U: case 0x03B4A4U: case 0x03B4D4U: case 0x03B4F6U: case 0x03B528U: case 0x03B620U:
    case 0x03B64AU: case 0x03B6C0U: case 0x03B6FEU: case 0x03B7AAU: case 0x03B7D0U: case 0x03B7E6U: case 0x03B828U: case 0x03B852U:
    case 0x03B88AU: case 0x03B89EU: case 0x03B8C8U: case 0x03B9A0U: case 0x03D648U: case 0x03D656U: case 0x03D7B8U: case 0x03D7D6U:
    case 0x03D7FCU: case 0x03D82AU: case 0x03D84EU: case 0x03D86EU: case 0x03D888U: case 0x03D904U: case 0x03D926U: case 0x03D964U:
    case 0x03D982U: case 0x03D9DEU: case 0x03DA16U: case 0x03DA44U: case 0x03DA70U: case 0x03DABCU: case 0x03DAE8U: case 0x03DB16U:
    case 0x03DB3EU: case 0x03DB6CU: case 0x03DB8EU: case 0x03DBDEU: case 0x03DC0AU: case 0x03DC38U: case 0x03DC58U: case 0x03DC7AU:
    case 0x03DCCEU: case 0x03DD04U: case 0x03DD20U: case 0x03DDB6U: case 0x03DE3CU: case 0x03DE7CU: case 0x03DEAAU: case 0x03DF06U:
    case 0x03DFBCU: case 0x03DFF0U: case 0x03E024U: case 0x03E06EU: case 0x03E09CU: case 0x03E0E6U: case 0x03E132U: case 0x03E17CU:
    case 0x03E1AAU: case 0x03E1E2U: case 0x03E21CU: case 0x03E24AU: case 0x03E260U: case 0x03E288U: case 0x03E2AAU: case 0x03E2C2U:
    case 0x03E2DEU: case 0x03E386U: case 0x03E3C6U: case 0x03E3F4U: case 0x03E450U: case 0x03E514U: case 0x03E548U: case 0x03E57CU:
    case 0x03E59CU: case 0x03E5CAU: case 0x03E5E4U: case 0x03E63EU: case 0x03E666U: case 0x03E68CU: case 0x03E6B8U: case 0x03E6E6U:
    case 0x03E712U: case 0x03E75EU: case 0x03E78AU: case 0x03E7B8U: case 0x03E802U: case 0x03E830U: case 0x03E87AU: case 0x03E8C6U:
    case 0x03E910U: case 0x03E93EU: case 0x03E960U: case 0x03E98EU: case 0x03E9B0U: case 0x03EA00U: case 0x03EA2CU: case 0x03EA5AU:
    case 0x03EA7EU: case 0x03EAB2U: case 0x03EACCU: case 0x03EAF0U: case 0x03EB62U: case 0x03EB90U: case 0x03EBAAU: case 0x03EBC6U:
    case 0x03EE48U: case 0x03EEB0U: case 0x03EEDCU: case 0x03EF04U: case 0x03EF18U: case 0x03EFA4U: case 0x03F12AU: case 0x03F16AU:
    case 0x03F17EU: case 0x03F192U: case 0x03F1C6U: case 0x041F62U: case 0x041FA0U: case 0x041FCAU: case 0x041FE8U: case 0x041FFEU:
    case 0x042016U: case 0x04202CU: case 0x042044U: case 0x04207CU: case 0x0436D0U: case 0x0436D8U: case 0x0436E6U: case 0x043826U:
    case 0x043882U: case 0x0438A6U: case 0x043914U: case 0x04394CU: case 0x043966U: case 0x0439BCU: case 0x043A58U: case 0x043A7CU:
    case 0x043A9CU: case 0x043AD8U: case 0x043B52U: case 0x043B84U: case 0x043BC4U: case 0x043C22U: case 0x043C42U: case 0x043C52U:
    case 0x043C7CU: case 0x043C96U: case 0x043DFEU: case 0x043E30U: case 0x043E4EU: case 0x043E7CU: case 0x043E96U: case 0x043EC8U:
    case 0x043EE2U: case 0x043F16U: case 0x043F52U: case 0x043F96U: case 0x043FB0U: case 0x043FD8U: case 0x04405AU: case 0x044114U:
    case 0x044146U: case 0x04415EU: case 0x044168U: case 0x0441C2U: case 0x0441DCU: case 0x0441E4U: case 0x0441ECU: case 0x0441F4U:
    case 0x0442A6U: case 0x04431EU: case 0x044344U: case 0x0443C6U: case 0x0443E0U: case 0x0443FAU: case 0x044438U: case 0x044452U:
    case 0x044482U: case 0x04449CU: case 0x044526U: case 0x044564U: case 0x044598U: case 0x047480U: case 0x0474A2U: case 0x0474AAU:
    case 0x0474CAU: case 0x0474EAU: case 0x04750CU: case 0x04752EU: case 0x047550U: case 0x047572U: case 0x047584U: case 0x047596U:
    case 0x0475D6U: case 0x04766CU: case 0x047680U: case 0x0476E2U: case 0x04775EU: case 0x047780U: case 0x0477ECU: case 0x04781AU:
    case 0x047848U: case 0x0478B6U: case 0x0478CCU: case 0x0478E4U: case 0x0478FEU: case 0x04791EU: case 0x047956U: case 0x047C36U:
    case 0x047CA6U: case 0x047CC0U: case 0x047CE4U: case 0x047D06U: case 0x047D2EU: case 0x047D4AU: case 0x047D6AU: case 0x047D86U:
    case 0x047DA6U: case 0x047DCCU: case 0x047DECU: case 0x047E02U: case 0x047E1CU: case 0x047E46U: case 0x047E98U: case 0x04A0ECU:
    case 0x04D4E4U: case 0x04D570U: case 0x04D686U: case 0x04D6AAU: case 0x052F44U: case 0x053C40U: case 0x053C5CU: case 0x053C78U:
    case 0x053CC0U: case 0x053E1EU: case 0x054528U: case 0x0551FEU: case 0x055236U: case 0x055ED8U: case 0x055EE4U: case 0x055F92U:
    case 0x055FC2U: case 0x055FD4U: case 0x05602EU: case 0x05612AU: case 0x0561B0U: case 0x0561C2U: case 0x05620CU: case 0x056254U:
    case 0x056290U: case 0x0562A8U: case 0x0562EEU: case 0x056314U: case 0x056358U: case 0x0563CCU: case 0x056468U: case 0x0564EEU:
    case 0x05657AU: case 0x0565B4U: case 0x057400U: case 0x05742EU: case 0x05745CU: case 0x057490U: case 0x0574BEU: case 0x057610U:
    case 0x05764AU: case 0x057686U: case 0x0576A4U: case 0x0576D6U: case 0x05779CU: case 0x057BE6U: case 0x057C0CU: case 0x058160U:
    case 0x0581B0U: case 0x058200U: case 0x05828AU: case 0x0582F4U: case 0x05837EU: case 0x058408U: case 0x05845AU: case 0x058702U:
    case 0x058734U: case 0x058788U: case 0x05879CU: case 0x0587CAU: case 0x0587F2U: case 0x058818U: case 0x0588BEU: case 0x0588F8U:
    case 0x058910U: case 0x058930U: case 0x058952U: case 0x05897CU: case 0x058996U: case 0x0589B8U: case 0x0589F8U: case 0x058A2EU:
    case 0x058A4EU: case 0x058A68U: case 0x058A90U: case 0x058AC0U: case 0x058B4CU: case 0x058B58U: case 0x058BA0U: case 0x058D00U:
    case 0x058D5AU: case 0x058D96U: case 0x0595DCU: case 0x0596B0U: case 0x05A2A2U: case 0x05A2B4U: case 0x05A2C6U: case 0x05A346U:
    case 0x05BDD4U: case 0x05BDE8U: case 0x05BDFCU: case 0x05BE52U: case 0x05DDB4U: case 0x0647CEU: case 0x064808U: case 0x064854U:
    case 0x064870U: case 0x064D96U: case 0x064DDEU: case 0x064DFCU: case 0x064E3EU: case 0x064EB8U: case 0x064F48U: case 0x064F90U:
    case 0x064FCAU: case 0x06503EU: case 0x0670FEU: case 0x067108U: case 0x067112U: case 0x0694EEU: case 0x06957EU: case 0x0695B6U:
    case 0x0695D4U: case 0x06967EU: case 0x069692U: case 0x0696A6U: case 0x0696ECU: case 0x06971CU: case 0x0697C2U: case 0x0697F8U:
    case 0x06982EU: case 0x06987CU: case 0x06989EU: case 0x06990CU: case 0x06BA82U: case 0x06BA96U: case 0x06BAAAU: case 0x06BE2CU:
    case 0x06BE7CU: case 0x06BEE2U: case 0x06BF1CU: case 0x06BF2AU: case 0x06BF5AU: case 0x06CE6AU: case 0x06CE76U: case 0x06CE92U:
    case 0x06CEF8U: case 0x06DB48U: case 0x06E0DAU: case 0x06E13CU: case 0x06E196U: case 0x06E1ACU: case 0x06E328U: case 0x06E37AU:
    case 0x06E432U: case 0x06E4A2U: case 0x06E4B6U: case 0x06E4F2U: case 0x06E538U: case 0x06E55CU: case 0x06E580U: case 0x06E5B8U:
    case 0x06EA72U: case 0x06EAACU: case 0x06EC10U: case 0x06EC74U: case 0x06EEF2U: case 0x06EF7CU: case 0x06EFE4U: case 0x06F012U:
    case 0x06F05EU: case 0x06F0C8U: case 0x06F1C2U: case 0x06F214U: case 0x06F23AU: case 0x06F280U: case 0x06F2DAU: case 0x06F336U:
    case 0x06F35CU: case 0x06F3B0U: case 0x06F40AU: case 0x06F4E0U: case 0x06F4FCU: case 0x06F620U: case 0x06F630U: case 0x06F65CU:
    case 0x06F6AAU: case 0x06F74EU: case 0x06F77AU: case 0x06F7E8U: case 0x06F850U: case 0x06F876U: case 0x06F950U: case 0x06F992U:
    case 0x06F9CAU: case 0x06FA08U: case 0x06FA46U: case 0x06FA70U: case 0x06FA98U: case 0x06FAC8U: case 0x06FB10U: case 0x06FBB0U:
    case 0x06FBD8U: case 0x07072AU: case 0x07079EU: case 0x0707D6U: case 0x070848U: case 0x0708BEU: case 0x0708C6U: case 0x070A66U:
    case 0x070A86U: case 0x070AA4U: case 0x070AB8U: case 0x070AE0U: case 0x070B22U: case 0x070B8AU: case 0x070C16U: case 0x070C4AU:
    case 0x070C92U: case 0x070CC0U: case 0x070CD6U: case 0x070DE2U: case 0x070DEAU: case 0x070E3CU: case 0x070E66U: case 0x070E7CU:
    case 0x070E96U: case 0x070EBAU: case 0x07285EU: case 0x072868U: case 0x072880U: case 0x0728B6U: case 0x0728E4U: case 0x07293EU:
    case 0x072988U: case 0x072E86U: case 0x072E9CU: case 0x0765DAU: case 0x076644U: case 0x076704U: case 0x07686EU: case 0x0768DEU:
    case 0x0769D8U: case 0x087EF6U: case 0x0880B0U: case 0x08827AU: case 0x088320U: case 0x088336U: case 0x088472U: case 0x08864AU:
    case 0x0886C0U: case 0x0887BEU: case 0x0889DAU: case 0x08994CU: case 0x0899C4U: case 0x089B04U: case 0x089B8EU: case 0x08A2E0U:
    case 0x08A6D2U: case 0x08A76CU: case 0x08A884U: case 0x08C044U: case 0x08C084U: case 0x08C0BEU: case 0x08C100U: case 0x08DF74U:
    case 0x08F5F2U: case 0x08F624U: case 0x0945C4U: case 0x09493AU: case 0x094996U: case 0x09931EU: case 0x09ED5CU: case 0x09EDA4U:
    case 0x0A2BFCU: case 0x0A2C24U: case 0x0A2C34U: case 0x0A2C4EU: case 0x0A2C92U: case 0x0A2CBAU: case 0x0A2E14U: case 0x0A2E4EU:
    case 0x0A2E50U: case 0x0A2E5CU: case 0x0A2E90U: case 0x0A2EA2U: case 0x0A2EA6U: case 0x0A2EB4U: case 0x0A2ECAU: case 0x0A2ED8U:
    case 0x0A2EEAU: case 0x0A2EF4U: case 0x0A2F0AU: case 0x0A2F14U: case 0x0A2F26U: case 0x0A2F3AU: case 0x0A2F50U: case 0x0A2F5AU:
    case 0x0A2F70U: case 0x0A2F76U: case 0x0A2F8CU: case 0x0A2F96U: case 0x0A2FB0U: case 0x0A2FD4U: case 0x0A2FEAU: case 0x0A2FF4U:
    case 0x0A300AU: case 0x0A3010U: case 0x0A3022U: case 0x0A302CU: case 0x0A303EU: case 0x0A3054U: case 0x0A308EU: case 0x0A3098U:
    case 0x0A30AAU: case 0x0A30B4U: case 0x0A30C6U: case 0x0A30D4U: case 0x0A30E0U: case 0x0A30EAU: case 0x0A30FCU: case 0x0A310EU:
    case 0x0A3120U: case 0x0A3132U: case 0x0A3148U: case 0x0A3186U: case 0x0A3198U: case 0x0A31A4U: case 0x0A3DDCU: case 0x0A3DF8U:
    case 0x0A43E4U: case 0x0A442EU: case 0x0A444EU: case 0x0A4458U: case 0x0A4462U: case 0x0A4480U: case 0x0A4494U: case 0x0A44A2U:
    case 0x0A44ACU: case 0x0A44C2U: case 0x0A44E2U: case 0x0A44F8U: case 0x0A450CU: case 0x0A453AU: case 0x0A456CU: case 0x0A4582U:
    case 0x0A45A2U: case 0x0A45C0U: case 0x0A4694U: case 0x0A46C2U: case 0x0A46C6U: case 0x0A46D0U: case 0x0A46E6U: case 0x0A46FEU:
    case 0x0A4714U: case 0x0A476CU: case 0x0A4776U: case 0x0A47D0U: case 0x0A4844U: case 0x0A486EU: case 0x0A4882U: case 0x0A4886U:
    case 0x0A4890U: case 0x0A489EU: case 0x0A49D6U: case 0x0A4A34U: case 0x0A4A3EU: case 0x0A4A4EU: case 0x0A4A5EU: case 0x0A4A6EU:
    case 0x0A4A92U: case 0x0A4AAEU: case 0x0A4ACEU: case 0x0A4ADEU: case 0x0A4B10U: case 0x0A4B36U: case 0x0A4B5CU: case 0x0A4B62U:
    case 0x0A4B88U: case 0x0A4B9CU: case 0x0A4BC6U: case 0x0A4BF6U: case 0x0A4C72U: case 0x0A4C96U: case 0x0A4CCEU: case 0x0A4D06U:
    case 0x0A4D22U: case 0x0A4D4EU: case 0x0A4D7AU: case 0x0A4D9AU: case 0x0A4DCAU: case 0x0A4E2CU: case 0x0A4E88U: case 0x0A4FDCU:
    case 0x0A5012U: case 0x0A5020U: case 0x0A502AU: case 0x0A5044U: case 0x0A5274U: case 0x0A52AEU: case 0x0A55C8U: case 0x0A563AU:
    case 0x0A5672U: case 0x0A56ACU: case 0x0A56C4U: case 0x0A56F6U: case 0x0A5870U: case 0x0A5908U: case 0x0A5942U: case 0x0A5964U:
    case 0x0A5A0CU: case 0x0A5A6CU: case 0x0A5A9CU: case 0x0A5AB4U: case 0x0A5AD4U: case 0x0A5AE8U: case 0x0A5B76U: case 0x0A5B84U:
    case 0x0A5B8EU: case 0x0A5B98U: case 0x0A5BCEU: case 0x0A5C04U: case 0x0A5C26U: case 0x0A5C6CU: case 0x0A5C84U: case 0x0A609CU:
    case 0x0A60EEU: case 0x0A6142U: case 0x0A6166U: case 0x0A831EU: case 0x0A83A4U: case 0x0A83F2U: case 0x0A8410U: case 0x0A8500U:
    case 0x0A852EU: case 0x0A8536U: case 0x0A854EU: case 0x0A8572U: case 0x0A8580U: case 0x0A8596U: case 0x0A85C0U: case 0x0A85C4U:
    case 0x0A8626U: case 0x0A863CU: case 0x0A8674U: case 0x0A8688U: case 0x0A869CU: case 0x0A86B0U: case 0x0A86BEU: case 0x0A86EEU:
    case 0x0A8730U: case 0x0A8744U: case 0x0A8792U: case 0x0A87D0U: case 0x0A87EAU: case 0x0A8818U: case 0x0A8830U: case 0x0A883EU:
    case 0x0A884CU: case 0x0A885CU: case 0x0A889AU: case 0x0A88B0U: case 0x0A88DEU: case 0x0A8908U: case 0x0A8930U: case 0x0A895EU:
    case 0x0A8972U: case 0x0A8986U: case 0x0A899CU: case 0x0A89EAU: case 0x0A8A2CU: case 0x0A8A40U: case 0x0A8A54U: case 0x0A8A72U:
    case 0x0A8A7AU: case 0x0A8AB2U: case 0x0A8AF0U: case 0x0A8B1EU: case 0x0A8B22U: case 0x0A8B46U: case 0x0A963EU: case 0x0A964AU:
    case 0x0A97ECU: case 0x0A97F6U: case 0x0A9800U: case 0x0A980CU: case 0x0A9822U: case 0x0A9866U: case 0x0A9896U: case 0x0A98B0U:
    case 0x0A98CEU: case 0x0A98E8U: case 0x0A990AU: case 0x0A9924U: case 0x0A9930U: case 0x0A994EU: case 0x0A9996U: case 0x0A99B0U:
    case 0x0A99C6U: case 0x0A99F6U: case 0x0A9A10U: case 0x0A9A4AU: case 0x0A9BE8U: case 0x0A9C24U: case 0x0A9C4EU: case 0x0A9CC8U:
    case 0x0A9D30U: case 0x0A9D4AU: case 0x0AA23CU: case 0x0AA2AAU: case 0x0AA2E0U: case 0x0AA31CU: case 0x0AA33EU: case 0x0AA3B8U:
    case 0x0AA3D6U: case 0x0AA456U: case 0x0AA480U: case 0x0AA4B2U: case 0x0AA4CCU: case 0x0AA4E2U: case 0x0AA4F2U: case 0x0AA4F6U:
    case 0x0AA504U: case 0x0AA548U: case 0x0AA5AAU: case 0x0AA5F2U: case 0x0AA5FCU: case 0x0AA608U: case 0x0AA630U: case 0x0AA67CU:
    case 0x0AA69CU: case 0x0AA6ACU: case 0x0AA732U: case 0x0AA74EU: case 0x0AA752U: case 0x0AA7B0U: case 0x0AA7B4U: case 0x0AA7FCU:
    case 0x0AA85AU: case 0x0AA8B8U: case 0x0AA94AU: case 0x0AA964U: case 0x0AA98AU: case 0x0AA9AEU: case 0x0AA9D2U: case 0x0AA9F6U:
    case 0x0AAA1AU: case 0x0AAA3EU: case 0x0AAAD8U: case 0x0AAAFCU: case 0x0AAB2EU: case 0x0AAB3EU: case 0x0AAB86U: case 0x0AAB9EU:
    case 0x0AABB4U: case 0x0ABA4AU: case 0x0ABAEEU: case 0x0ABAFEU: case 0x0ABB2CU: case 0x0ABB62U: case 0x0ABB82U: case 0x0ABB9CU:
    case 0x0ABBC4U: case 0x0ABC22U: case 0x0ABC30U: case 0x0ABCAEU: case 0x0ABCB4U: case 0x0ABD22U: case 0x0ABD52U: case 0x0ABDCEU:
    case 0x0ABDEAU: case 0x0ABEC4U: case 0x0ABF1EU: case 0x0AC2F2U: case 0x0AC376U: case 0x0AC3A2U: case 0x0AC3D4U: case 0x0AC3DAU:
    case 0x0AC3FEU: case 0x0AC40AU: case 0x0AC42AU: case 0x0AC48AU: case 0x0AC4B6U: case 0x0AC4E4U: case 0x0AC502U: case 0x0AC554U:
    case 0x0AC572U: case 0x0AC5C8U: case 0x0AC602U: case 0x0AC62EU: case 0x0AC662U: case 0x0AC6B6U: case 0x0AC754U: case 0x0AC7D6U:
    case 0x0AEE76U: case 0x0AEF34U: case 0x0AEFA4U: case 0x0AF03CU: case 0x0AF076U: case 0x0AF130U: case 0x0AF192U: case 0x0AF1CCU:
    case 0x0AF21CU: case 0x0AF2FEU: case 0x0AF380U: case 0x0AF452U: case 0x0AF47EU: case 0x0AF500U: case 0x0AF528U: case 0x0AF588U:
    case 0x0AF5EEU: case 0x0AF662U: case 0x0AF692U: case 0x0AF6C4U: case 0x0AF6D6U: case 0x0AF736U: case 0x0AF7F8U: case 0x0AF808U:
    case 0x0AF83EU: case 0x0AF8C0U: case 0x0AF948U: case 0x0AFA2EU: case 0x0AFA9EU: case 0x0AFAD6U: case 0x0AFAFAU: case 0x0AFB4AU:
    case 0x0AFB60U: case 0x0AFB8AU: case 0x0AFC00U: case 0x0AFC38U: case 0x0AFC5CU: case 0x0AFCACU: case 0x0AFCC2U: case 0x0AFCF6U:
    case 0x0AFD9AU: case 0x0AFDD2U: case 0x0AFDF6U: case 0x0AFE60U: case 0x0AFEB0U: case 0x0AFECAU: case 0x0AFF48U: case 0x0AFFAAU:
    case 0x0AFFD8U: case 0x0B0074U: case 0x0B009CU: case 0x0B00CAU: case 0x0B00E4U: case 0x0B014EU: case 0x0B016EU: case 0x0B01B8U:
    case 0x0B0208U: case 0x0B029AU: case 0x0B02B4U: case 0x0B0312U: case 0x0B032EU: case 0x0B03AAU: case 0x0B03F0U: case 0x0B0428U:
    case 0x0B04C0U: case 0x0B051CU: case 0x0B053EU: case 0x0B0590U: case 0x0B05FCU: case 0x0B0636U: case 0x0B0666U: case 0x0B06C6U:
    case 0x0B0798U: case 0x0B07BAU: case 0x0B0808U: case 0x0B0850U: case 0x0B0880U: case 0x0B08A8U: case 0x0B08FAU: case 0x0B0914U:
    case 0x0B09F4U: case 0x0B0A0EU: case 0x0B0A66U: case 0x0B0A82U: case 0x0B0B28U: case 0x0B0BB4U: case 0x0B0C2CU: case 0x0B0C8AU:
    case 0x0B0C9EU: case 0x0B0CEEU: case 0x0B0D0CU: case 0x0B0D1EU: case 0x0B0D7EU: case 0x0B0DA6U: case 0x0B0DDEU: case 0x0B0DF4U:
    case 0x0B0E26U: case 0x0B0E72U: case 0x0B0ED6U: case 0x0B0EF2U: case 0x0B0F56U: case 0x0B0F6CU: case 0x0B0FAAU: case 0x0B0FCEU:
    case 0x0B103AU: case 0x0B1086U: case 0x0B10C4U: case 0x0B1110U: case 0x0B11E0U: case 0x0B12A0U: case 0x0B1360U: case 0x0B1382U:
    case 0x0B1438U: case 0x0B146AU: case 0x0B15AAU: case 0x0B15D4U: case 0x0B15DAU: case 0x0B1610U: case 0x0B175EU: case 0x0B17D0U:
    case 0x0B1862U: case 0x0B18ACU: case 0x0B196EU: case 0x0B27B8U: case 0x0B2844U: case 0x0B288CU: case 0x0B291EU: case 0x0B299EU:
    case 0x0B29AEU: case 0x0B788EU: case 0x0B7958U: case 0x0B7A02U: case 0x0B7A1AU: case 0x0B7A94U: case 0x0B7AA0U: case 0x0B7ACCU:
    case 0x0B7B26U: case 0x0B7B3AU: case 0x0B7C1AU: case 0x0B7C3EU: case 0x0B7C88U: case 0x0B7CAEU: case 0x0B7D2AU: case 0x0B7D72U:
    case 0x0B7DA4U: case 0x0B7DF0U: case 0x0B7E1EU: case 0x0B7E66U: case 0x0B7E8CU: case 0x0B7EF2U: case 0x0B7F44U: case 0x0B7F6EU:
    case 0x0B7FC0U: case 0x0B7FDCU: case 0x0B7FF2U: case 0x0B8092U: case 0x0B818EU: case 0x0B81C6U: case 0x0B828CU: case 0x0B8300U:
    case 0x0B8FB0U: case 0x0B8FD4U: case 0x0B98D8U: case 0x0B99B2U: case 0x0B9A02U: case 0x0B9C68U: case 0x0B9CF6U: case 0x0BB530U:
    case 0x0BB784U: case 0x0BB7AAU: case 0x0BB7F4U: case 0x0BB85AU: case 0x0BB888U: case 0x0BB8AAU: case 0x0BB8CCU: case 0x0BB90EU:
    case 0x0BB926U: case 0x0BB9E4U: case 0x0BBA48U: case 0x0BBAC6U: case 0x0BCA80U: case 0x0BCB6CU: case 0x0BCC6CU: case 0x0BCC82U:
    case 0x0BCCACU: case 0x0BCD3CU: case 0x0BCD44U: case 0x0BCD7CU: case 0x0BCD9EU: case 0x0BCDE2U: case 0x0BD22AU: case 0x0BD254U:
    case 0x0BD312U: case 0x0BD35EU: case 0x0BD394U: case 0x0BD3BEU: case 0x0BD420U: case 0x0BD44CU: case 0x0BD4B2U: case 0x0BD50EU:
    case 0x0BD518U: case 0x0BD54EU: case 0x0BD5BAU: case 0x0BD5FCU: case 0x0BDC34U: case 0x0BDC3CU: case 0x0BF5A0U: case 0x0BF682U:
    case 0x0BF68CU: case 0x0BF69CU: case 0x0BF77AU: case 0x0BF7A2U: case 0x0BF7E2U: case 0x0BF80EU: case 0x0BF844U: case 0x0BF884U:
    case 0x0BF930U: case 0x0BF94EU: case 0x0BF970U: case 0x0BF97CU: case 0x0BF9BCU: case 0x0BF9D8U: case 0x0BF9ECU: case 0x0BFA0AU:
    case 0x0BFA36U: case 0x0BFA50U: case 0x0BFA70U: case 0x0BFA92U: case 0x0BFAAEU: case 0x0BFB3CU: case 0x0BFBB8U: case 0x0BFBE6U:
    case 0x0BFC26U: case 0x0BFC40U: case 0x0BFC82U: case 0x0BFCD6U: case 0x0BFD3CU: case 0x0BFD5EU: case 0x0BFD82U: case 0x0BFDEAU:
    case 0x0BFE3CU: case 0x0BFE56U: case 0x0BFE9AU: case 0x0BFEA6U: case 0x0BFECAU: case 0x0BFED8U: case 0x0BFEE6U: case 0x0BFEF4U:
    case 0x0BFF12U: case 0x0BFF4EU: case 0x0BFF62U: case 0x0BFF96U: case 0x0C005CU: case 0x0C00E0U: case 0x0C013CU: case 0x0C01A4U:
    case 0x0C01D6U: case 0x0C023AU: case 0x0C02D2U: case 0x0C0364U: case 0x0C038EU: case 0x0C03A6U: case 0x0C03EEU: case 0x0C043CU:
    case 0x0C0484U: case 0x0C04F0U: case 0x0C053EU: case 0x0C0586U: case 0x0C05C2U: case 0x0C05E4U: case 0x0C062EU: case 0x0C06B0U:
    case 0x0C06ECU: case 0x0C0726U: case 0x0C0752U: case 0x0C0782U: case 0x0C0920U: case 0x0C098AU: case 0x0C09A4U: case 0x0C09ECU:
    case 0x0C0A2EU: case 0x0C3704U: case 0x0C373EU: case 0x0C3778U: case 0x0C37B2U: case 0x0C37D6U: case 0x0C3804U: case 0x0C3850U:
    case 0x0C3886U: case 0x0C38BCU: case 0x0C38FEU: case 0x0C3930U: case 0x0C394AU: case 0x0C3994U: case 0x0C39B8U: case 0x0C39CEU:
    case 0x0C39F4U: case 0x0C3A0AU: case 0x0C3AB2U: case 0x0C3ADEU: case 0x0C3B14U: case 0x0C3B4EU: case 0x0C3B72U: case 0x0C3B88U:
    case 0x0C3BC6U: case 0x0C3C24U: case 0x0C3C48U: case 0x0C3C82U: case 0x0C3CB6U: case 0x0C3CCCU: case 0x0C3D06U: case 0x0C3D20U:
    case 0x0C3D66U: case 0x0C3DC0U: case 0x0C3DE4U: case 0x0C3DFAU: case 0x0C3E54U: case 0x0C3E8AU: case 0x0C3EC0U: case 0x0C3EFAU:
    case 0x0C3F34U: case 0x0C3F6EU: case 0x0C3F92U: case 0x0C3FC0U: case 0x0C400CU: case 0x0C4030U: case 0x0C404AU: case 0x0C4076U:
    case 0x0C408CU: case 0x0C4178U: case 0x0C4194U: case 0x0C41AAU: case 0x0C422EU: case 0x0C4270U: case 0x0C42C4U: case 0x0C4352U:
    case 0x0C43D0U: case 0x0C43F4U: case 0x0C44B2U: case 0x0C44CAU: case 0x0C450EU: case 0x0C4532U: case 0x0C6248U: case 0x0C624CU:
    case 0x0C62F6U: case 0x0C633EU: case 0x0C639AU: case 0x0C63DCU: case 0x0C63FEU: case 0x0C6454U: case 0x0C6492U: case 0x0C64B8U:
    case 0x0C6504U: case 0x0C652CU: case 0x0C6584U: case 0x0C65EEU: case 0x0C662AU: case 0x0C6636U: case 0x0C66F0U: case 0x0C6706U:
    case 0x0C681EU: case 0x0C682EU: case 0x0C6858U: case 0x0C6960U: case 0x0C69AEU: case 0x0C69CEU: case 0x0C6A40U: case 0x0C6A78U:
    case 0x0C6C84U: case 0x0C6CEAU: case 0x0C6D86U: case 0x0C6DAEU: case 0x0C738AU: case 0x0C73D0U: case 0x0C73F4U: case 0x0C740AU:
    case 0x0C742EU: case 0x0C7444U: case 0x0C749AU: case 0x0C74CAU: case 0x0C7574U: case 0x0C75B4U: case 0x0C75CEU: case 0x0C75E4U:
    case 0x0C7648U: case 0x0C7654U: case 0x0C766EU: case 0x0C7684U: case 0x0C76E8U: case 0x0C76F4U: case 0x0C773EU: case 0x0C776EU:
    case 0x0C7786U: case 0x0C779CU: case 0x0C77E8U: case 0x0C781AU: case 0x0C782CU: case 0x0C7886U: case 0x0C78A6U: case 0x0C792AU:
    case 0x0C799AU: case 0x0C79A2U: case 0x0C79AAU: case 0x0C79F0U: case 0x0C8A7CU: case 0x0C8B88U: case 0x0C8C9CU: case 0x0C8CDAU:
    case 0x0C8CE6U: case 0x0C8CF2U: case 0x0C8CFEU: case 0x0C8D20U: case 0x0C8DDAU: case 0x0C8E16U: case 0x0C8E76U: case 0x0C8EF2U:
    case 0x0C8F82U: case 0x0C8F9AU: case 0x0C8FD6U: case 0x0C90D4U: case 0x0C9164U: case 0x0C9194U: case 0x0C91C4U: case 0x0C91F4U:
    case 0x0C92E0U: case 0x0C92F4U: case 0x0C9366U: case 0x0C93BCU: case 0x0C9482U: case 0x0C9656U: case 0x0C967CU: case 0x0C96B8U:
    case 0x0CD326U: case 0x0CD350U: case 0x0CD364U: case 0x0CD392U: case 0x0CD526U: case 0x0CD55EU: case 0x0CD678U: case 0x0CD74EU:
    case 0x0CD7BAU: case 0x0CD7F2U: case 0x0CD84AU: case 0x0CD870U: case 0x0CD94CU: case 0x0CD960U: case 0x0CD982U: case 0x0CD996U:
    case 0x0CD9BCU: case 0x0CD9D4U: case 0x0CDA88U: case 0x0CDAD6U: case 0x0CDAF2U: case 0x0CDB7EU: case 0x0CDBD4U: case 0x0CDC44U:
    case 0x0CDDCAU: case 0x0CDE14U: case 0x0CDE50U: case 0x0CDF2CU: case 0x0CDF4AU: case 0x0CE014U: case 0x0CE282U: case 0x0CE2E2U:
    case 0x0CE312U: case 0x0CE336U: case 0x0CE370U: case 0x0CE3A8U: case 0x0CE3D8U: case 0x0CF166U: case 0x0CF2C0U: case 0x0CF39CU:
    case 0x0CF4A6U: case 0x0CF558U: case 0x0CF5A4U: case 0x0CF5E6U: case 0x0CF5F2U: case 0x0CF610U: case 0x0CF6B6U: case 0x0CF6F0U:
    case 0x0CF842U: case 0x0CF87CU: case 0x0CF948U: case 0x0CF954U: case 0x0CF970U: case 0x0CF9A8U: case 0x0CF9D0U: case 0x0CFAB8U:
    case 0x0CFACEU: case 0x0CFB48U: case 0x0CFB74U: case 0x0CFBE6U: case 0x0CFC28U: case 0x0CFC76U: case 0x0CFC8CU: case 0x0CFCD4U:
    case 0x0CFD14U: case 0x0CFE50U: case 0x0CFE80U: case 0x0CFE98U: case 0x0CFF18U: case 0x0CFF68U: case 0x0D025CU: case 0x0D02BCU:
    case 0x0D0438U: case 0x0D0492U: case 0x0D0538U: case 0x0D0572U: case 0x0D1FC4U: case 0x0D2064U: case 0x0D20C2U: case 0x0D21E2U:
    case 0x0D224CU: case 0x0D2290U: case 0x0D2304U: case 0x0D2372U: case 0x0D2378U: case 0x0D238AU: case 0x0D2430U: case 0x0D244AU:
    case 0x0D24ECU: case 0x0D2502U: case 0x0D250CU: case 0x0D25DAU: case 0x0D2662U: case 0x0D2786U: case 0x0D2800U: case 0x0D2A18U:
    case 0x0D2A60U: case 0x0D2ABEU: case 0x0D2AF6U: case 0x0D2B2EU: case 0x0D2B68U: case 0x0D2BE0U: case 0x0D2C10U: case 0x0D2C28U:
    case 0x0D2C5CU: case 0x0D2CB0U: case 0x0D2CDEU: case 0x0D2D42U: case 0x0D2D7AU: case 0x0D2D9AU: case 0x0D2F5AU: case 0x0D2FB8U:
    case 0x0D31E8U: case 0x0D322EU: case 0x0D32D4U: case 0x0D3306U: case 0x0D3368U: case 0x0D33E6U: case 0x0D345EU: case 0x0D3576U:
    case 0x0D35BCU: case 0x0D4486U: case 0x0D4498U: case 0x0D44A8U: case 0x0D44E4U: case 0x0D44FEU: case 0x0D4536U: case 0x0D4552U:
    case 0x0D4576U: case 0x0D458CU: case 0x0D45CAU: case 0x0D45E4U: case 0x0D4618U: case 0x0D4634U: case 0x0D4654U: case 0x0D466EU:
    case 0x0D46AAU: case 0x0D46C6U: case 0x0D46EEU: case 0x0D4710U: case 0x0D473CU: case 0x0D4750U: case 0x0D4774U: case 0x0D47ACU:
    case 0x0D47F4U: case 0x0D4818U: case 0x0D483AU: case 0x0D485CU: case 0x0D4868U: case 0x0D4894U: case 0x0D48F2U: case 0x0D491EU:
    case 0x0D4972U: case 0x0D49D8U: case 0x0D4A12U: case 0x0D4A48U: case 0x0D4C62U: case 0x0D4C78U: case 0x0D5BBAU: case 0x0D5DF6U:
    case 0x0D5E32U: case 0x0D606EU: case 0x0D651AU: case 0x0D6536U: case 0x0D653CU: case 0x0D655AU: case 0x0D658EU: case 0x0D6592U:
    case 0x0D65B0U: case 0x0D65DCU: case 0x0D6624U: case 0x0D6678U: case 0x0D670CU: case 0x0D681CU: case 0x0D682AU: case 0x0D683CU:
    case 0x0D6842U: case 0x0D7004U: case 0x0D705AU: case 0x0D7088U: case 0x0D713EU: case 0x0D715CU: case 0x0D7194U: case 0x0D7240U:
    case 0x0D7318U: case 0x0D731EU: case 0x0D7332U: case 0x0D7346U: case 0x0D736AU: case 0x0D73D0U: case 0x0D742CU: case 0x0D7444U:
    case 0x2F22BEU: case 0x2F22ECU: case 0x2F23D8U: case 0x2F244AU:
        return true;
    default: return false;
    }
}

bool has_second_translation(std::uint32_t handler) noexcept {
    switch (handler) {
    case 0x00214AU: case 0x00480AU: case 0x004846U: case 0x00487EU: case 0x0048BAU: case 0x0048F4U: case 0x0049DCU: case 0x004BE2U:
    case 0x004C2EU: case 0x004C82U: case 0x004CDAU: case 0x004D28U: case 0x004D5EU: case 0x004D94U: case 0x004DCAU: case 0x004E54U:
    case 0x004F7AU: case 0x004FC2U: case 0x005066U: case 0x00507EU: case 0x005096U: case 0x0050AEU: case 0x0050C6U: case 0x0050DEU:
    case 0x0050F6U: case 0x00510EU: case 0x005126U: case 0x005138U: case 0x005162U: case 0x0051A2U: case 0x0051CCU: case 0x0051F6U:
    case 0x005220U: case 0x00524AU: case 0x005274U: case 0x00529EU: case 0x0052C8U: case 0x0052F2U: case 0x00535EU: case 0x005404U:
    case 0x0055D4U: case 0x0055E0U: case 0x0055ECU: case 0x0055F8U: case 0x005604U: case 0x005610U: case 0x00561CU: case 0x005628U:
    case 0x005634U: case 0x005640U: case 0x00564CU: case 0x005658U: case 0x005664U: case 0x005670U: case 0x00567CU: case 0x005688U:
    case 0x005694U: case 0x0056A0U: case 0x0056ACU: case 0x0056B8U: case 0x0056C4U: case 0x0056D0U: case 0x0056DCU: case 0x0056E8U:
    case 0x0056F4U: case 0x005700U: case 0x00570CU: case 0x005718U: case 0x005724U: case 0x005730U: case 0x00573CU: case 0x005748U:
    case 0x005754U: case 0x005760U: case 0x00576CU: case 0x005778U: case 0x005784U: case 0x005790U: case 0x00579CU: case 0x0057A8U:
    case 0x0057B4U: case 0x0057C0U: case 0x0057CCU: case 0x0057D8U: case 0x0057E4U: case 0x0057F0U: case 0x0057FCU: case 0x005808U:
    case 0x005814U: case 0x005820U: case 0x00582CU: case 0x005838U: case 0x005844U: case 0x005850U: case 0x00585CU: case 0x005868U:
    case 0x005874U: case 0x005880U: case 0x00588CU: case 0x005898U: case 0x0058A4U: case 0x0058B0U: case 0x0058BCU: case 0x0058C8U:
    case 0x0058D4U: case 0x0058E0U: case 0x0058ECU: case 0x0058F8U: case 0x005904U: case 0x005910U: case 0x005A48U: case 0x005AA4U:
    case 0x005C10U: case 0x005E6CU: case 0x005EECU: case 0x005F40U: case 0x00603CU: case 0x008452U: case 0x008476U: case 0x00A270U:
    case 0x00A2B0U: case 0x00A2B2U: case 0x00A2F6U: case 0x00A304U: case 0x00A342U: case 0x00ADEEU: case 0x00AE3AU: case 0x00AE5CU:
    case 0x00AF00U: case 0x00AF16U: case 0x00AF36U: case 0x00AF76U: case 0x00AFB8U: case 0x00AFC2U: case 0x00AFE6U: case 0x00B048U:
    case 0x00B066U: case 0x00B146U: case 0x00B164U: case 0x00B19AU: case 0x00B2C2U: case 0x00B2D6U: case 0x00B328U: case 0x00B3DAU:
    case 0x00B3FEU: case 0x00B4A4U: case 0x00B4D0U: case 0x00B50EU: case 0x00B51CU: case 0x00B5ACU: case 0x00B5C8U: case 0x00B608U:
    case 0x00B648U: case 0x00B6F0U: case 0x00B798U: case 0x00B840U: case 0x00B8CCU: case 0x00B976U: case 0x00B986U: case 0x00B9D4U:
    case 0x00B9F0U: case 0x00BA2CU: case 0x00BA4AU: case 0x00BA60U: case 0x00BA78U: case 0x00BA8EU: case 0x00BAA6U: case 0x00BAC6U:
    case 0x00BADEU: case 0x00BAFCU: case 0x00D0F2U: case 0x00D154U: case 0x00D16CU: case 0x00D21CU: case 0x00D252U: case 0x00D268U:
    case 0x00D2E6U: case 0x00D2FCU: case 0x00D370U: case 0x00D3A6U: case 0x00D3F8U: case 0x00D448U: case 0x00D45EU: case 0x00D4CCU:
    case 0x00D500U: case 0x00D5F0U: case 0x00D5F8U: case 0x00D94CU: case 0x00D982U: case 0x00D9C2U: case 0x00D9C8U: case 0x00DC44U:
    case 0x00DD24U: case 0x00DDEEU: case 0x00DFB0U: case 0x00E00AU: case 0x0103CAU: case 0x0103E6U: case 0x0104B0U: case 0x010562U:
    case 0x01059EU: case 0x0105C2U: case 0x010652U: case 0x0106A4U: case 0x0106AAU: case 0x010712U: case 0x0107A2U: case 0x010832U:
    case 0x010898U: case 0x0108BAU: case 0x010958U: case 0x0109C4U: case 0x0109F8U: case 0x010A54U: case 0x010A6CU: case 0x010AD0U:
    case 0x010AF2U: case 0x010B90U: case 0x010C0CU: case 0x010C3CU: case 0x010CCCU: case 0x010D2CU: case 0x014438U: case 0x01448AU:
    case 0x0148CCU: case 0x0148D6U: case 0x014980U: case 0x014996U: case 0x014A62U: case 0x014ABAU: case 0x014AF8U: case 0x014B20U:
    case 0x014B44U: case 0x014B66U: case 0x014B9EU: case 0x014BC0U: case 0x014BD6U: case 0x014C4CU: case 0x014C62U: case 0x014C84U:
    case 0x014CA0U: case 0x014CC2U: case 0x014CD8U: case 0x014CF4U: case 0x014D2AU: case 0x014D3CU: case 0x014D72U: case 0x014D84U:
    case 0x014DB6U: case 0x014DD4U: case 0x014E04U: case 0x01E050U: case 0x01E080U: case 0x01E0C2U: case 0x01E0F2U: case 0x01E14CU:
    case 0x01E176U: case 0x01E18CU: case 0x01E1E6U: case 0x01E1FCU: case 0x01E21CU: case 0x01E25CU: case 0x01E282U: case 0x01E2BAU:
    case 0x01E2EAU: case 0x01E346U: case 0x01EF1CU: case 0x01EFBCU: case 0x01EFEAU: case 0x01F030U: case 0x01F060U: case 0x01F174U:
    case 0x01F1CAU: case 0x01F1E6U: case 0x01F2E2U: case 0x01F32AU: case 0x020958U: case 0x020A58U: case 0x020ABAU: case 0x020AE4U:
    case 0x020B04U: case 0x020B46U: case 0x020BBAU: case 0x020C10U: case 0x020C90U: case 0x020CDEU: case 0x020DAEU: case 0x020E10U:
    case 0x020E3AU: case 0x020E5AU: case 0x020EA4U: case 0x020F48U: case 0x020F88U: case 0x020FAAU: case 0x020FBAU: case 0x021004U:
    case 0x021046U: case 0x021086U: case 0x0210AEU: case 0x021106U: case 0x02113AU: case 0x021158U: case 0x021176U: case 0x0211CEU:
    case 0x0211FCU: case 0x021244U: case 0x02124AU: case 0x02132CU: case 0x0213ACU: case 0x0213BEU: case 0x0213EEU: case 0x021400U:
    case 0x02145EU: case 0x021478U: case 0x0214ACU: case 0x0214C6U: case 0x021504U: case 0x021524U: case 0x021546U: case 0x021576U:
    case 0x0215E0U: case 0x021642U: case 0x02168AU: case 0x021692U: case 0x021786U: case 0x0217B6U: case 0x0217CEU: case 0x02185AU:
    case 0x0218D4U: case 0x0218ECU: case 0x021940U: case 0x021986U: case 0x021998U: case 0x021B2CU: case 0x021B44U: case 0x021B98U:
    case 0x021BDEU: case 0x021BF0U: case 0x021C7EU: case 0x021CA0U: case 0x039FA2U: case 0x039FB6U: case 0x039FCAU: case 0x03A110U:
    case 0x03A122U: case 0x03A14AU: case 0x03A242U: case 0x03A258U: case 0x03A81EU: case 0x03A8E2U: case 0x03A908U: case 0x03A982U:
    case 0x03A9B8U: case 0x03A9D4U: case 0x03AA30U: case 0x03AA7EU: case 0x03AAE0U: case 0x03AB1CU: case 0x03AB68U: case 0x03B5A6U:
    case 0x03B5D0U: case 0x03B708U: case 0x03B710U: case 0x03B718U: case 0x03B730U: case 0x03B76CU: case 0x03B944U: case 0x03B974U:
    case 0x03B9C8U: case 0x03BA44U: case 0x03D69EU: case 0x03D6C4U: case 0x03DD70U: case 0x03DDBAU: case 0x03DDF6U: case 0x03DE1CU:
    case 0x03EBF4U: case 0x03EBFCU: case 0x03EC04U: case 0x03EC76U: case 0x03ED52U: case 0x03EDA4U: case 0x03EDCEU: case 0x03EDFCU:
    case 0x03EE12U: case 0x03EE24U: case 0x040CE0U: case 0x040CEEU: case 0x040CFCU: case 0x040D10U: case 0x040D22U: case 0x040DEEU:
    case 0x040E4AU: case 0x040EB8U: case 0x040FAEU: case 0x040FCEU: case 0x041048U: case 0x0410E6U: case 0x04115AU: case 0x04119CU:
    case 0x04121AU: case 0x041258U: case 0x0412E6U: case 0x04130EU: case 0x04139AU: case 0x0413B6U: case 0x0413F0U: case 0x04140AU:
    case 0x04143AU: case 0x041462U: case 0x04147EU: case 0x041498U: case 0x0414CCU: case 0x04151CU: case 0x04158CU: case 0x0415FEU:
    case 0x041618U: case 0x04162EU: case 0x041652U: case 0x041668U: case 0x0416BAU: case 0x0416C4U: case 0x0416E8U: case 0x041702U:
    case 0x041788U: case 0x0417B6U: case 0x0417CCU: case 0x041836U: case 0x041852U: case 0x041872U: case 0x04188CU: case 0x041914U:
    case 0x0419E2U: case 0x041A5AU: case 0x041A74U: case 0x041B8CU: case 0x041CACU: case 0x041D12U: case 0x041D2CU: case 0x041D70U:
    case 0x041D8AU: case 0x041E22U: case 0x041E4AU: case 0x041EACU: case 0x041ED4U: case 0x041F08U: case 0x041F22U: case 0x041F48U:
    case 0x04209EU: case 0x0420A6U: case 0x0420AEU: case 0x042158U: case 0x0421D2U: case 0x0421FCU: case 0x042216U: case 0x04226EU:
    case 0x045728U: case 0x045770U: case 0x0457D6U: case 0x0457ECU: case 0x045804U: case 0x04581CU: case 0x045852U: case 0x045882U:
    case 0x0458B8U: case 0x0458D4U: case 0x045906U: case 0x045998U: case 0x0459CEU: case 0x0459F6U: case 0x045A34U: case 0x045A40U:
    case 0x045A6EU: case 0x045A8EU: case 0x045B06U: case 0x045B24U: case 0x045B72U: case 0x045B8EU: case 0x045BECU: case 0x045C08U:
    case 0x045C18U: case 0x045C50U: case 0x045C92U: case 0x045CB2U: case 0x045CE2U: case 0x045CECU: case 0x045D1EU: case 0x045D38U:
    case 0x045D9AU: case 0x045DA8U: case 0x045DB0U: case 0x045E5CU: case 0x045ED8U: case 0x045F40U: case 0x045FDAU: case 0x046036U:
    case 0x046080U: case 0x046084U: case 0x0460EAU: case 0x046124U: case 0x048172U: case 0x0481C4U: case 0x04820AU: case 0x048220U:
    case 0x048238U: case 0x04824EU: case 0x04826AU: case 0x048280U: case 0x0482B4U: case 0x0484BCU: case 0x0484CAU: case 0x0484E6U:
    case 0x048538U: case 0x04856CU: case 0x048598U: case 0x0485E2U: case 0x048638U: case 0x048652U: case 0x048674U: case 0x0486EAU:
    case 0x048718U: case 0x048730U: case 0x048762U: case 0x048786U: case 0x048830U: case 0x048838U: case 0x0488C8U: case 0x04894AU:
    case 0x048984U: case 0x04900EU: case 0x049094U: case 0x0490CEU: case 0x049102U: case 0x049158U: case 0x04916EU: case 0x0491A2U:
    case 0x0491BAU: case 0x0491CEU: case 0x04921CU: case 0x049236U: case 0x049272U: case 0x0492CEU: case 0x0498F2U: case 0x0498FAU:
    case 0x049908U: case 0x049910U: case 0x049918U: case 0x049936U: case 0x049954U: case 0x04996AU: case 0x0499E6U: case 0x049A06U:
    case 0x049A1CU: case 0x049A40U: case 0x049A56U: case 0x049A74U: case 0x049A90U: case 0x049ACCU: case 0x049AF4U: case 0x049B36U:
    case 0x049B62U: case 0x049BEAU: case 0x049C10U: case 0x049C36U: case 0x049C50U: case 0x049C6EU: case 0x049CECU: case 0x049D20U:
    case 0x049D68U: case 0x049D80U: case 0x049DAEU: case 0x049DB4U: case 0x049DCEU: case 0x049E0EU: case 0x049E32U: case 0x049E50U:
    case 0x049E62U: case 0x049E82U: case 0x049E9EU: case 0x049EC0U: case 0x049EDEU: case 0x049F24U: case 0x049F40U: case 0x049F5AU:
    case 0x049F8EU: case 0x049FBEU: case 0x049FE6U: case 0x04A002U: case 0x04A020U: case 0x04A03EU: case 0x04A07AU: case 0x04A096U:
    case 0x04A0DAU: case 0x04A0E2U: case 0x04A0F6U: case 0x04A140U: case 0x04A176U: case 0x04A1C0U: case 0x04A208U: case 0x04A214U:
    case 0x04A2ECU: case 0x04A31CU: case 0x04A334U: case 0x04A36AU: case 0x04A3B8U: case 0x04A3F6U: case 0x04D22EU: case 0x04D250U:
    case 0x04D266U: case 0x04D29CU: case 0x04D334U: case 0x04D488U: case 0x04D4CCU: case 0x04D6C2U: case 0x04D76CU: case 0x04D8E4U:
    case 0x04D962U: case 0x04D9AEU: case 0x04D9BCU: case 0x04DE32U: case 0x04DED4U: case 0x04DF6EU: case 0x04DF88U: case 0x04E016U:
    case 0x04E04EU: case 0x04E11CU: case 0x052744U: case 0x052768U: case 0x052850U: case 0x0528E2U: case 0x052904U: case 0x052906U:
    case 0x052B1CU: case 0x052BB6U: case 0x052BDEU: case 0x052C36U: case 0x052C9AU: case 0x052D68U: case 0x052D74U: case 0x052D8CU:
    case 0x052DA4U: case 0x052E52U: case 0x052E7CU: case 0x052E98U: case 0x052F0AU: case 0x052F26U: case 0x052F2CU: case 0x05368AU:
    case 0x053692U: case 0x053BDAU: case 0x053BE8U: case 0x053C18U: case 0x053CEAU: case 0x053CF0U: case 0x053D10U: case 0x053D5AU:
    case 0x053DEAU: case 0x053E26U: case 0x053EC6U: case 0x053FB2U: case 0x053FECU: case 0x053FFEU: case 0x054026U: case 0x05405CU:
    case 0x0540C4U: case 0x0540EAU: case 0x054850U: case 0x054896U: case 0x0548E2U: case 0x054924U: case 0x054D28U: case 0x054D4EU:
    case 0x054D94U: case 0x054DB6U: case 0x054E00U: case 0x054E20U: case 0x054E56U: case 0x054E76U: case 0x054EA2U: case 0x055F20U:
    case 0x055F72U: case 0x056C00U: case 0x056D78U: case 0x056D98U: case 0x056DB8U: case 0x056DD8U: case 0x056E18U: case 0x057192U:
    case 0x0571BCU: case 0x057212U: case 0x0572BEU: case 0x0572D2U: case 0x057504U: case 0x0578EAU: case 0x0578FEU: case 0x057912U:
    case 0x057960U: case 0x0579BCU: case 0x0579CEU: case 0x0579E0U: case 0x057A26U: case 0x057B7CU: case 0x059844U: case 0x0598F8U:
    case 0x059910U: case 0x05995AU: case 0x0599CAU: case 0x0599E0U: case 0x059A26U: case 0x059A3EU: case 0x059A80U: case 0x059AEAU:
    case 0x059CF2U: case 0x059D80U: case 0x059E1AU: case 0x059ECCU: case 0x059F44U: case 0x059F54U: case 0x059FCEU: case 0x059FDCU:
    case 0x05A00AU: case 0x05A03CU: case 0x05A062U: case 0x05B22AU: case 0x05B284U: case 0x05B2DAU: case 0x05B31EU: case 0x05B340U:
    case 0x05B394U: case 0x05B3B8U: case 0x05BC3EU: case 0x05BC94U: case 0x05BCF2U: case 0x05BD14U: case 0x05BD5CU: case 0x05BE74U:
    case 0x05BEFEU: case 0x05BF3AU: case 0x05BF8CU: case 0x05C0F6U: case 0x05C14AU: case 0x05C186U: case 0x05C1D2U: case 0x05C1E8U:
    case 0x05C21CU: case 0x05DAFCU: case 0x05DB06U: case 0x05DB10U: case 0x05DB1AU: case 0x05DB9AU: case 0x05DC3EU: case 0x05DC6EU:
    case 0x05DC76U: case 0x05DDDCU: case 0x05DEE8U: case 0x05DF0CU: case 0x05DF30U: case 0x05DF48U: case 0x05E0BEU: case 0x05E0E2U:
    case 0x05E104U: case 0x05E14AU: case 0x05E1F0U: case 0x05E208U: case 0x05E21AU: case 0x05E224U: case 0x05E252U: case 0x05E270U:
    case 0x05E296U: case 0x05E6E6U: case 0x05E71AU: case 0x05E7F4U: case 0x05E864U: case 0x05E8AAU: case 0x05E8B8U: case 0x05EA52U:
    case 0x05EC1AU: case 0x05ECE2U: case 0x05ECF2U: case 0x05ED56U: case 0x064A94U: case 0x064B00U: case 0x064B52U: case 0x064B78U:
    case 0x0657C4U: case 0x065864U: case 0x0659A0U: case 0x0659DAU: case 0x0659F2U: case 0x065A46U: case 0x06711CU: case 0x06722CU:
    case 0x067266U: case 0x06729CU: case 0x0672F0U: case 0x067308U: case 0x06743CU: case 0x06748AU: case 0x0675B2U: case 0x0675F0U:
    case 0x0676F8U: case 0x06772EU: case 0x06781AU: case 0x067850U: case 0x067984U: case 0x067990U: case 0x067A28U: case 0x067B14U:
    case 0x067B4EU: case 0x067C68U: case 0x067C98U: case 0x067CE2U: case 0x068096U: case 0x06812EU: case 0x068578U: case 0x0685C4U:
    case 0x068724U: case 0x06877CU: case 0x068E22U: case 0x068EDAU: case 0x068F3EU: case 0x068F94U: case 0x0690ACU: case 0x069118U:
    case 0x069170U: case 0x06918AU: case 0x0691F0U: case 0x069250U: case 0x069274U: case 0x06ACFCU: case 0x06AD62U: case 0x06ADA2U:
    case 0x06AE5AU: case 0x06AEA2U: case 0x06AEB2U: case 0x06AF3EU: case 0x06AF44U: case 0x06AF54U: case 0x06B00AU: case 0x06B020U:
    case 0x06B090U: case 0x06B0A8U: case 0x06B176U: case 0x06B17EU: case 0x06B190U: case 0x06B282U: case 0x06B2B2U: case 0x06B2E0U:
    case 0x06B358U: case 0x06B38EU: case 0x06B420U: case 0x06B46CU: case 0x06B594U: case 0x06B60EU: case 0x06B64AU: case 0x06B68CU:
    case 0x06BABEU: case 0x06BB00U: case 0x06BB42U: case 0x06BB74U: case 0x06BC30U: case 0x06BC48U: case 0x06BFBEU: case 0x06BFEEU:
    case 0x06C2AEU: case 0x06C302U: case 0x06C34CU: case 0x06C41AU: case 0x06C452U: case 0x06C46CU: case 0x06C4DAU: case 0x06C4F4U:
    case 0x06CDE4U: case 0x06CDEEU: case 0x06CE36U: case 0x06CE5CU: case 0x06CF06U: case 0x06CF18U: case 0x06CF76U: case 0x06CFF2U:
    case 0x06D058U: case 0x06D09EU: case 0x06D13CU: case 0x06D1A8U: case 0x06D214U: case 0x06D27AU: case 0x06D2F6U: case 0x06D358U:
    case 0x06D376U: case 0x06D87AU: case 0x06D922U: case 0x06DA2EU: case 0x06DA76U: case 0x06DA90U: case 0x06DAC6U: case 0x06DB1EU:
    case 0x06DE1EU: case 0x06DE38U: case 0x06DE42U: case 0x06DE8AU: case 0x06DEA0U: case 0x06DEDEU: case 0x06DF0EU: case 0x06DF5AU:
    case 0x06DF60U: case 0x06DFA8U: case 0x06DFBEU: case 0x06DFFCU: case 0x06E024U: case 0x06E044U: case 0x06E056U: case 0x06E092U:
    case 0x06E0C2U: case 0x06FE12U: case 0x06FE6AU: case 0x06FE94U: case 0x06FEECU: case 0x06FF16U: case 0x06FF1CU: case 0x06FF32U:
    case 0x06FF62U: case 0x06FF88U: case 0x06FFF6U: case 0x07001CU: case 0x07009AU: case 0x07011AU: case 0x07013AU: case 0x070170U:
    case 0x07017CU: case 0x0704CCU: case 0x07053EU: case 0x07059EU: case 0x070602U: case 0x071172U: case 0x07117EU: case 0x071198U:
    case 0x0711A4U: case 0x0711BEU: case 0x0711E6U: case 0x071212U: case 0x071230U: case 0x071256U: case 0x071268U: case 0x071310U:
    case 0x071334U: case 0x07136EU: case 0x071388U: case 0x0713A4U: case 0x0713CEU: case 0x0713F8U: case 0x0715B4U: case 0x0716B2U:
    case 0x0716E4U: case 0x07172EU: case 0x071758U: case 0x071DCAU: case 0x071E0CU: case 0x071F20U: case 0x071F56U: case 0x071F96U:
    case 0x071FD0U: case 0x071FE0U: case 0x072032U: case 0x07203CU: case 0x072056U: case 0x072070U: case 0x072090U: case 0x0720D6U:
    case 0x07211CU: case 0x072128U: case 0x072156U: case 0x07217AU: case 0x072192U: case 0x0721D2U: case 0x0721F6U: case 0x072200U:
    case 0x07221AU: case 0x07222EU: case 0x07223AU: case 0x0722D2U: case 0x072342U: case 0x072350U: case 0x07235EU: case 0x0723A2U:
    case 0x0723C6U: case 0x0723D0U: case 0x072416U: case 0x072452U: case 0x07247AU: case 0x072D8CU: case 0x072D9AU: case 0x072DA4U:
    case 0x072DB2U: case 0x0738F8U: case 0x073972U: case 0x073BFEU: case 0x073C70U: case 0x073C94U: case 0x075E3AU: case 0x075F4CU:
    case 0x075FDCU: case 0x075FF6U: case 0x07603EU: case 0x0760A6U: case 0x076110U: case 0x076144U: case 0x07618AU: case 0x0761A0U:
    case 0x0761FCU: case 0x0763B8U: case 0x076462U: case 0x07658AU: case 0x076E88U: case 0x076EAEU: case 0x076FC2U: case 0x076FFCU:
    case 0x077042U: case 0x077080U: case 0x0770E8U: case 0x077140U: case 0x07766CU: case 0x077698U: case 0x0776E4U: case 0x077704U:
    case 0x077736U: case 0x07777AU: case 0x07779AU: case 0x0777E0U: case 0x07792AU: case 0x077932U: case 0x077952U: case 0x077A3AU:
    case 0x0870F8U: case 0x087126U: case 0x0871E4U: case 0x0871F4U: case 0x08720EU: case 0x087588U: case 0x087592U: case 0x0875B2U:
    case 0x087BE8U: case 0x087C6EU: case 0x087CA4U: case 0x087D34U: case 0x087D54U: case 0x087D92U: case 0x087DB6U: case 0x087DDEU:
    case 0x088198U: case 0x088394U: case 0x0883BAU: case 0x088496U: case 0x08854EU: case 0x088576U: case 0x0885EEU: case 0x088802U:
    case 0x088A76U: case 0x088B2AU: case 0x088BF2U: case 0x088C22U: case 0x0897A2U: case 0x089814U: case 0x0898F0U: case 0x089934U:
    case 0x08A21AU: case 0x08A25CU: case 0x08A374U: case 0x08A418U: case 0x08B87AU: case 0x08B91EU: case 0x08BBB8U: case 0x08BD66U:
    case 0x08BDDEU: case 0x08BE8CU: case 0x08BE98U: case 0x08BEB0U: case 0x08BEC8U: case 0x08BFB0U: case 0x08BFC4U: case 0x08BFD8U:
    case 0x08C024U: case 0x08C310U: case 0x08C39CU: case 0x08C442U: case 0x08C496U: case 0x08C4B0U: case 0x08C534U: case 0x08C54EU:
    case 0x08C566U: case 0x08C58AU: case 0x08C5B0U: case 0x08C5CEU: case 0x08C5E6U: case 0x08CE16U: case 0x08CE24U: case 0x08CE32U:
    case 0x08CE40U: case 0x08CE4EU: case 0x08CE5CU: case 0x08CE6AU: case 0x08CE78U: case 0x08CF58U: case 0x08CF86U: case 0x08CFA0U:
    case 0x08CFBCU: case 0x08CFE6U: case 0x08D004U: case 0x08D152U: case 0x08D170U: case 0x08D40AU: case 0x08D436U: case 0x08D450U:
    case 0x08D484U: case 0x08D4ACU: case 0x08D4CAU: case 0x08D4EAU: case 0x08D500U: case 0x08D52EU: case 0x08D54CU: case 0x08D570U:
    case 0x08D584U: case 0x08D598U: case 0x08D5BCU: case 0x08D5F0U: case 0x08D61EU: case 0x08D638U: case 0x08D684U: case 0x08D6D6U:
    case 0x08D714U: case 0x08D752U: case 0x08D768U: case 0x08D7BCU: case 0x08D7C2U: case 0x08D800U: case 0x08D81EU: case 0x08D838U:
    case 0x08D870U: case 0x08D8AEU: case 0x08D8E0U: case 0x08D95AU: case 0x08D988U: case 0x08D9CAU: case 0x08D9E8U: case 0x08DA0CU:
    case 0x08DA30U: case 0x08DA72U: case 0x08DAA2U: case 0x08DAC6U: case 0x08DAFAU: case 0x08DB8EU: case 0x08DBD6U: case 0x08DBFAU:
    case 0x08DC22U: case 0x08DC46U: case 0x08DC6AU: case 0x08DC8EU: case 0x08DCACU: case 0x08DCD0U: case 0x08DCFCU: case 0x08DD3AU:
    case 0x08DD56U: case 0x08DD7CU: case 0x08DD9AU: case 0x08DDE2U: case 0x08DE08U: case 0x08DE48U: case 0x08DE6CU: case 0x08DE8AU:
    case 0x08DEA8U: case 0x08DEECU: case 0x08DF12U: case 0x08DFB0U: case 0x08DFCEU: case 0x08E010U: case 0x08E03AU: case 0x08E0E2U:
    case 0x08E112U: case 0x08E1F2U: case 0x08E20EU: case 0x08E21AU: case 0x08E226U: case 0x08E232U: case 0x08E324U: case 0x08E338U:
    case 0x08E372U: case 0x08E412U: case 0x08E480U: case 0x08E734U: case 0x08E75EU: case 0x08F352U: case 0x08F3ACU: case 0x08F3EEU:
    case 0x08F440U: case 0x08F47CU: case 0x08F4ACU: case 0x08F4B8U: case 0x08F4E8U: case 0x08F52CU: case 0x08F54EU: case 0x08F666U:
    case 0x08F6AAU: case 0x08F6D4U: case 0x08F8BCU: case 0x08F8DEU: case 0x08F94CU: case 0x08FD06U: case 0x092C12U: case 0x092C38U:
    case 0x092C60U: case 0x092DD8U: case 0x092E00U: case 0x092E58U: case 0x092F0CU: case 0x092F6AU: case 0x093034U: case 0x093058U:
    case 0x09308CU: case 0x093092U: case 0x0930DAU: case 0x093122U: case 0x09316AU: case 0x0931BAU: case 0x093248U: case 0x093262U:
    case 0x09327AU: case 0x0932A2U: case 0x093318U: case 0x093330U: case 0x09334AU: case 0x0933AAU: case 0x0933D2U: case 0x093428U:
    case 0x09348EU: case 0x0934A4U: case 0x0934F4U: case 0x09352CU: case 0x093546U: case 0x0935A0U: case 0x093614U: case 0x093636U:
    case 0x093676U: case 0x093692U: case 0x0936BEU: case 0x093736U: case 0x09373EU: case 0x093764U: case 0x0937DCU: case 0x0937ECU:
    case 0x0937FCU: case 0x09380CU: case 0x09381CU: case 0x093832U: case 0x093848U: case 0x093864U: case 0x09387EU: case 0x0938AEU:
    case 0x0938FAU: case 0x09390AU: case 0x093966U: case 0x093B08U: case 0x093B42U: case 0x093BBEU: case 0x093BE0U: case 0x093C20U:
    case 0x093C34U: case 0x093C3CU: case 0x093C44U: case 0x093C56U: case 0x093CCEU: case 0x093CFEU: case 0x093D56U: case 0x093D7EU:
    case 0x093DDAU: case 0x093DECU: case 0x093F00U: case 0x093FB0U: case 0x093FC2U: case 0x093FEAU: case 0x09405EU: case 0x094074U:
    case 0x09409EU: case 0x094100U: case 0x094140U: case 0x094152U: case 0x0941B4U: case 0x0941E0U: case 0x094298U: case 0x094350U:
    case 0x0943BAU: case 0x094466U: case 0x09462EU: case 0x094706U: case 0x094782U: case 0x09478EU: case 0x0947F0U: case 0x094804U:
    case 0x09482EU: case 0x0949B4U: case 0x0949D2U: case 0x096012U: case 0x096068U: case 0x0960FAU: case 0x096128U: case 0x09618CU:
    case 0x0961E2U: case 0x0963C0U: case 0x0963FEU: case 0x096464U: case 0x096488U: case 0x0964BEU: case 0x096514U: case 0x096658U:
    case 0x0966B6U: case 0x0966CCU: case 0x098FE6U: case 0x099032U: case 0x099062U: case 0x099128U: case 0x099142U: case 0x0991BAU:
    case 0x0991C4U: case 0x0991DEU: case 0x099284U: case 0x099306U: case 0x0994E0U: case 0x09954EU: case 0x09966AU: case 0x099704U:
    case 0x099746U: case 0x099B3AU: case 0x099BBCU: case 0x09A310U: case 0x09DBF0U: case 0x09DD26U: case 0x09DD68U: case 0x09DE3AU:
    case 0x09DE68U: case 0x09DEACU: case 0x09DED0U: case 0x09DF34U: case 0x09DF56U: case 0x09DFE8U: case 0x09E010U: case 0x09E0EAU:
    case 0x09E0EEU: case 0x09E136U: case 0x09E1EAU: case 0x09E238U: case 0x09E2B8U: case 0x09E2CCU: case 0x09E2D8U: case 0x09E37EU:
    case 0x09E458U: case 0x09E496U: case 0x09E55EU: case 0x09E5FEU: case 0x09E660U: case 0x09E676U: case 0x09E6E6U: case 0x09E708U:
    case 0x09E74EU: case 0x09E784U: case 0x09E7B6U: case 0x09E804U: case 0x09E8B2U: case 0x09E92CU: case 0x09E954U: case 0x09E986U:
    case 0x09E9B0U: case 0x09EAD0U: case 0x09EB1EU: case 0x09EC06U: case 0x09EC2AU: case 0x09EC42U: case 0x09EC92U: case 0x09EDBCU:
    case 0x09EDE8U: case 0x09EE10U: case 0x09EE40U: case 0x09EEBEU: case 0x09EEDEU: case 0x09F3C0U: case 0x09F3D6U: case 0x09F46CU:
    case 0x09F4B4U: case 0x09F4C2U: case 0x09F4D8U: case 0x09F4E6U: case 0x09F4EEU: case 0x09F4F8U: case 0x09F512U: case 0x09F522U:
    case 0x09F534U: case 0x09F562U: case 0x09F574U: case 0x09F58EU: case 0x09F5B6U: case 0x09F5CCU: case 0x09F5DEU: case 0x09F652U:
    case 0x09F74EU: case 0x09F75EU: case 0x09FF44U: case 0x09FF66U: case 0x09FFAAU: case 0x09FFF2U: case 0x0A0040U: case 0x0A005EU:
    case 0x0A0074U: case 0x0A0092U: case 0x0A0122U: case 0x0A0168U: case 0x0A0174U: case 0x0A0192U: case 0x0A01A8U: case 0x0A01C2U:
    case 0x0A01E0U: case 0x0A0200U: case 0x0A022EU: case 0x0A0238U: case 0x0A027EU: case 0x0A0320U: case 0x0A032AU: case 0x0A0398U:
    case 0x0A03A8U: case 0x0A03C4U: case 0x0A03DCU: case 0x0A03F6U: case 0x0A040EU: case 0x0A0428U: case 0x0A0440U: case 0x0A045EU:
    case 0x0A061AU: case 0x0A063CU: case 0x0A0680U: case 0x0A06ACU: case 0x0A070AU: case 0x0A0762U: case 0x0A07DAU: case 0x0A08A2U:
    case 0x0A08C6U: case 0x0A08DEU: case 0x0A091EU: case 0x0A09CCU: case 0x0A09D6U: case 0x0A09EEU: case 0x0A0A10U: case 0x0A0A2AU:
    case 0x0A0A5AU: case 0x0A0A84U: case 0x0A0AB6U: case 0x0A0D3AU: case 0x0A0DAEU: case 0x0A0E16U: case 0x0ABE08U: case 0x0ABE58U:
    case 0x0ABF78U: case 0x0ABFECU: case 0x0AC008U: case 0x0AC01CU: case 0x0AC030U: case 0x0AC0F8U: case 0x0AC154U: case 0x0AC19CU:
    case 0x0AC1DCU: case 0x0AC28EU: case 0x0AC884U: case 0x0AC8D4U: case 0x0AC8F0U: case 0x0AC960U: case 0x0AC9F8U: case 0x0ACA08U:
    case 0x0ACA58U: case 0x0ACA6CU: case 0x0ACABCU: case 0x0ACB1EU: case 0x0ACB6EU: case 0x0ACC2AU: case 0x0ACC6EU: case 0x0ACCAAU:
    case 0x0ACCB4U: case 0x0ACCF2U: case 0x0ACD18U: case 0x0ACDA2U: case 0x0ACDE2U: case 0x0ACDF2U: case 0x0ACEA8U: case 0x0ACF78U:
    case 0x0ACFBEU: case 0x0AD04AU: case 0x0AD13EU: case 0x0AD162U: case 0x0AD18AU: case 0x0AD1B2U: case 0x0AD1F0U: case 0x0B5784U:
    case 0x0B578EU: case 0x0B5798U: case 0x0B57AAU: case 0x0B57D0U: case 0x0B59F4U: case 0x0B5A10U: case 0x0B5A46U: case 0x0B5A86U:
    case 0x0B5A90U: case 0x0B5AAAU: case 0x0B5B40U: case 0x0B5C40U: case 0x0B5C6EU: case 0x0B5D56U: case 0x0B5D98U: case 0x0B5DB4U:
    case 0x0B5E12U: case 0x0B5E2EU: case 0x0B5E94U: case 0x0B5F7CU: case 0x0B5FAAU: case 0x0B6082U: case 0x0B60E2U: case 0x0B612EU:
    case 0x0B616EU: case 0x0B61AEU: case 0x0B624EU: case 0x0B6286U: case 0x0B62A2U: case 0x0B62F2U: case 0x0B630EU: case 0x0B63A6U:
    case 0x0B6476U: case 0x0B6562U: case 0x0B65DEU: case 0x0B6662U: case 0x0B66A2U: case 0x0B66C8U: case 0x0B66FCU: case 0x0B9850U:
    case 0x0B9918U: case 0x0B9B36U: case 0x0B9B4EU: case 0x0B9B9CU: case 0x0B9C4EU: case 0x0B9C62U: case 0x0BB4C6U: case 0x0BE184U:
    case 0x0BE1E6U: case 0x0BE2C8U: case 0x0BE5ECU: case 0x0BE614U: case 0x0BE6BCU: case 0x0BE6D0U: case 0x0BE716U: case 0x0BE72CU:
    case 0x0BE752U: case 0x0BE768U: case 0x0BE784U: case 0x0BE7DAU: case 0x0BE7F0U: case 0x0C1526U: case 0x0C15DEU: case 0x0C15F6U:
    case 0x0C1616U: case 0x0C162EU: case 0x0C1646U: case 0x0C1668U: case 0x0C16B0U: case 0x0C16F8U: case 0x0C1700U: case 0x0C1744U:
    case 0x0C1756U: case 0x0C17A0U: case 0x0C17C0U: case 0x0C182AU: case 0x0C1866U: case 0x0C18DAU: case 0x0C1944U: case 0x0C1A3AU:
    case 0x0C1A48U: case 0x0C1A62U: case 0x0C1A9CU: case 0x0C1B7AU: case 0x0C1B9AU: case 0x0C1BD8U: case 0x0C1C08U: case 0x0C1C50U:
    case 0x0C1CB4U: case 0x0C1CE8U: case 0x0C1D0AU: case 0x0C1D2AU: case 0x0C20DAU: case 0x0C2122U: case 0x0C220EU: case 0x0C537AU:
    case 0x0C5382U: case 0x0C5418U: case 0x0C5480U: case 0x0C54A4U: case 0x0C54C6U: case 0x0C54E8U: case 0x0C550AU: case 0x0C553EU:
    case 0x0C554CU: case 0x0C558CU: case 0x0C55CCU: case 0x0C560CU: case 0x0C568EU: case 0x0C56EEU: case 0x0C5718U: case 0x0C5774U:
    case 0x0C5780U: case 0x0C5828U: case 0x0C5874U: case 0x0C8176U: case 0x0C81C2U: case 0x0C8242U: case 0x0C88D4U: case 0x0C8A70U:
    case 0x0C9212U: case 0x0C9242U: case 0x0C925AU: case 0x0C9268U: case 0x0C9290U: case 0x0C92A2U: case 0x0C94A6U: case 0x0C9526U:
    case 0x0CA68CU: case 0x0CA6E2U: case 0x0CBF16U: case 0x0CBF5AU: case 0x0CBFAAU: case 0x0CC18AU: case 0x0CC1D4U: case 0x0CC1F0U:
    case 0x0CC210U: case 0x0CC218U: case 0x0CC27AU: case 0x0CC432U: case 0x0CC47CU: case 0x0CE446U: case 0x0CE49EU: case 0x0CE4C4U:
    case 0x0CE56CU: case 0x0D04F0U: case 0x0D0520U: case 0x0D2DCEU: case 0x0D2DE6U: case 0x0D2EFCU: case 0x0D360CU: case 0x0D3620U:
    case 0x0D5B3EU: case 0x0D5B94U: case 0x0D5BA4U: case 0x0D5C44U: case 0x0D5C5AU: case 0x0D5C84U: case 0x0D5C9AU: case 0x0D5E72U:
    case 0x0D5EA2U: case 0x0D5ED0U: case 0x0D5F94U: case 0x0D603EU: case 0x0D6068U: case 0x0D609EU: case 0x0D7AA8U: case 0x0D7ADAU:
    case 0x058DCEU: case 0x058E2EU: case 0x086608U: case 0x08662AU: case 0x08664AU: case 0x086C9CU: case 0x086CC6U: case 0x08E9BEU:
    case 0x08E9D8U: case 0x08E9EEU: case 0x08EA0EU: case 0x08EA3AU: case 0x08EA5CU: case 0x08EAF0U: case 0x08EB66U:
        return true;
    default: return false;
    }
}

bool CampaignActor::run_named_state(u32 handler) {
    switch (handler) {
    case 0x058DCEU: f_058DCE(); return true;
    case 0x058E2EU: f_058E2E(); return true;
    case 0x086608U: f_086608(); return true;
    case 0x08662AU: f_08662A(); return true;
    case 0x08664AU: f_08664A(3U); return true;     // as for 0x086CC6
    case 0x086C9CU: f_086C9C(); return true;
    case 0x086CC6U: f_086CC6(3U); return true;     // D1 of the credits, which the director before it in the list has drawn
    case 0x08E9BEU: f_08E9BE(); return true;
    case 0x08E9D8U: f_08E9D8(); return true;
    case 0x08E9EEU: f_08E9EE(); return true;
    case 0x08EA0EU: f_08EA0E(); return true;
    case 0x08EA3AU: f_08EA3A(); return true;
    case 0x08EA5CU: f_08EA5C(); return true;
    case 0x08EAF0U: f_08EAF0(); return true;
    case 0x08EB66U: f_08EB66(); return true;
    case 0x00214AU: f_00214A(); return true;
    case 0x00480AU: f_00480A(); return true;
    case 0x004846U: f_004846(); return true;
    case 0x00487EU: f_00487E(); return true;
    case 0x0048BAU: f_0048BA(); return true;
    case 0x0048F4U: f_0048F4(); return true;
    case 0x0049DCU: f_0049DC(); return true;
    case 0x004BE2U: f_004BE2(); return true;
    case 0x004C2EU: f_004C2E(); return true;
    case 0x004C82U: f_004C82(); return true;
    case 0x004CDAU: f_004CDA(); return true;
    case 0x004D28U: f_004D28(); return true;
    case 0x004D5EU: f_004D5E(); return true;
    case 0x004D94U: f_004D94(); return true;
    case 0x004DCAU: f_004DCA(); return true;
    case 0x004E54U: f_004E54(); return true;
    case 0x0023B0U: leave(); return true;       // what 0x00A652 names: the object goes in its next step
    case 0x004F5EU: f_004F5E(); return true;
    case 0x004F7AU: f_004F7A(); return true;
    case 0x004FC2U: f_004FC2(); return true;
    case 0x005066U: f_005066(); return true;
    case 0x00507EU: f_00507E(); return true;
    case 0x005096U: f_005096(); return true;
    case 0x0050AEU: f_0050AE(); return true;
    case 0x0050C6U: f_0050C6(); return true;
    case 0x0050DEU: f_0050DE(); return true;
    case 0x0050F6U: f_0050F6(); return true;
    case 0x00510EU: f_00510E(); return true;
    case 0x005126U: f_005126(); return true;
    case 0x005138U: f_005138(); return true;
    case 0x005162U: f_005162(); return true;
    case 0x0051A2U: f_0051A2(); return true;
    case 0x0051CCU: f_0051CC(); return true;
    case 0x0051F6U: f_0051F6(); return true;
    case 0x005220U: f_005220(); return true;
    case 0x00524AU: f_00524A(); return true;
    case 0x005274U: f_005274(); return true;
    case 0x00529EU: f_00529E(); return true;
    case 0x0052C8U: f_0052C8(); return true;
    case 0x0052F2U: f_0052F2(); return true;
    case 0x00535EU: f_00535E(); return true;
    case 0x005404U: f_005404(); return true;
    case 0x0054D6U: f_0054D6(); return true;
    case 0x00550EU: f_00550E(); return true;
    case 0x0055D4U: f_0055D4(); return true;
    case 0x0055E0U: f_0055E0(); return true;
    case 0x0055ECU: f_0055EC(); return true;
    case 0x0055F8U: f_0055F8(); return true;
    case 0x005604U: f_005604(); return true;
    case 0x005610U: f_005610(); return true;
    case 0x00561CU: f_00561C(); return true;
    case 0x005628U: f_005628(); return true;
    case 0x005634U: f_005634(); return true;
    case 0x005640U: f_005640(); return true;
    case 0x00564CU: f_00564C(); return true;
    case 0x005658U: f_005658(); return true;
    case 0x005664U: f_005664(); return true;
    case 0x005670U: f_005670(); return true;
    case 0x00567CU: f_00567C(); return true;
    case 0x005688U: f_005688(); return true;
    case 0x005694U: f_005694(); return true;
    case 0x0056A0U: f_0056A0(); return true;
    case 0x0056ACU: f_0056AC(); return true;
    case 0x0056B8U: f_0056B8(); return true;
    case 0x0056C4U: f_0056C4(); return true;
    case 0x0056D0U: f_0056D0(); return true;
    case 0x0056DCU: f_0056DC(); return true;
    case 0x0056E8U: f_0056E8(); return true;
    case 0x0056F4U: f_0056F4(); return true;
    case 0x005700U: f_005700(); return true;
    case 0x00570CU: f_00570C(); return true;
    case 0x005718U: f_005718(); return true;
    case 0x005724U: f_005724(); return true;
    case 0x005730U: f_005730(); return true;
    case 0x00573CU: f_00573C(); return true;
    case 0x005748U: f_005748(); return true;
    case 0x005754U: f_005754(); return true;
    case 0x005760U: f_005760(); return true;
    case 0x00576CU: f_00576C(); return true;
    case 0x005778U: f_005778(); return true;
    case 0x005784U: f_005784(); return true;
    case 0x005790U: f_005790(); return true;
    case 0x00579CU: f_00579C(); return true;
    case 0x0057A8U: f_0057A8(); return true;
    case 0x0057B4U: f_0057B4(); return true;
    case 0x0057C0U: f_0057C0(); return true;
    case 0x0057CCU: f_0057CC(); return true;
    case 0x0057D8U: f_0057D8(); return true;
    case 0x0057E4U: f_0057E4(); return true;
    case 0x0057F0U: f_0057F0(); return true;
    case 0x0057FCU: f_0057FC(); return true;
    case 0x005808U: f_005808(); return true;
    case 0x005814U: f_005814(); return true;
    case 0x005820U: f_005820(); return true;
    case 0x00582CU: f_00582C(); return true;
    case 0x005838U: f_005838(); return true;
    case 0x005844U: f_005844(); return true;
    case 0x005850U: f_005850(); return true;
    case 0x00585CU: f_00585C(); return true;
    case 0x005868U: f_005868(); return true;
    case 0x005874U: f_005874(); return true;
    case 0x005880U: f_005880(); return true;
    case 0x00588CU: f_00588C(); return true;
    case 0x005898U: f_005898(); return true;
    case 0x0058A4U: f_0058A4(); return true;
    case 0x0058B0U: f_0058B0(); return true;
    case 0x0058BCU: f_0058BC(); return true;
    case 0x0058C8U: f_0058C8(); return true;
    case 0x0058D4U: f_0058D4(); return true;
    case 0x0058E0U: f_0058E0(); return true;
    case 0x0058ECU: f_0058EC(); return true;
    case 0x0058F8U: f_0058F8(); return true;
    case 0x005904U: f_005904(); return true;
    case 0x005910U: f_005910(); return true;
    case 0x005A48U: f_005A48(); return true;
    case 0x005AA4U: f_005AA4(); return true;
    case 0x005B04U: f_005B04(); return true;
    case 0x005B5AU: f_005B5A(); return true;
    case 0x005BB0U: f_005BB0(); return true;
    case 0x005C10U: f_005C10(); return true;
    case 0x005C62U: f_005C62(); return true;
    case 0x005E6CU: f_005E6C(); return true;
    case 0x005EECU: f_005EEC(); return true;
    case 0x005F40U: f_005F40(); return true;
    case 0x005F6CU: f_005F6C(); return true;
    case 0x005FA4U: f_005FA4(); return true;
    case 0x005FD4U: f_005FD4(); return true;
    case 0x005FE4U: f_005FE4(); return true;
    case 0x006008U: f_006008(); return true;
    case 0x006034U: f_006034(); return true;
    case 0x00603CU: f_00603C(); return true;
    case 0x006044U: f_006044(); return true;
    case 0x006058U: f_006058(); return true;
    case 0x0060C6U: f_0060C6(); return true;
    case 0x008452U: f_008452(); return true;
    case 0x008476U: f_008476(); return true;
    case 0x008598U: f_008598(); return true;
    case 0x0085DAU: f_0085DA(); return true;
    case 0x0085F0U: f_0085F0(); return true;
    case 0x00865AU: f_00865A(); return true;
    case 0x0086E8U: f_0086E8(); return true;
    case 0x0086FEU: f_0086FE(); return true;
    case 0x008764U: f_008764(); return true;
    case 0x0087F6U: f_0087F6(); return true;
    case 0x008814U: f_008814(); return true;
    case 0x00881CU: f_00881C(); return true;
    case 0x008824U: f_008824(); return true;
    case 0x008830U: f_008830(); return true;
    case 0x00889EU: f_00889E(); return true;
    case 0x0088E2U: f_0088E2(); return true;
    case 0x0088F8U: f_0088F8(); return true;
    case 0x008962U: f_008962(); return true;
    case 0x008A20U: f_008A20(); return true;
    case 0x008A6CU: f_008A6C(); return true;
    case 0x008B0AU: f_008B0A(); return true;
    case 0x008B18U: f_008B18(); return true;
    case 0x008B4AU: f_008B4A(); return true;
    case 0x008B86U: f_008B86(); return true;
    case 0x00A088U: f_00A088(); return true;
    case 0x00A128U: f_00A128(); return true;
    case 0x00A168U: f_00A168(); return true;
    case 0x00A20AU: f_00A20A(); return true;
    case 0x00A242U: f_00A242(); return true;
    case 0x00A256U: f_00A256(); return true;
    case 0x00A270U: f_00A270(); return true;
    case 0x00A2B0U: f_00A2B0(); return true;
    case 0x00A2B2U: f_00A2B2(); return true;
    case 0x00A2F6U: f_00A2F6(); return true;
    case 0x00A304U: f_00A304(); return true;
    case 0x00A342U: f_00A342(0U); return true;
    case 0x00A374U: f_00A374(); return true;
    case 0x00A3CCU: f_00A3CC(); return true;
    case 0x00A442U: f_00A442(); return true;
    case 0x00A48CU: f_00A48C(); return true;
    case 0x00A4C6U: f_00A4C6(); return true;
    case 0x00A4D2U: f_00A4D2(); return true;
    case 0x00A4FAU: f_00A4FA(); return true;
    case 0x00A5B2U: f_00A5B2(); return true;
    case 0x00A5D8U: f_00A5D8(); return true;
    case 0x00A616U: f_00A616(); return true;
    case 0x00A652U: f_00A652(); return true;
    case 0x00A66AU: f_00A66A(); return true;
    case 0x00A6AEU: f_00A6AE(); return true;
    case 0x00A6EEU: f_00A6EE(); return true;
    case 0x00ADD2U: f_00ADD2(); return true;
    case 0x00ADEEU: f_00ADEE(); return true;
    case 0x00AE3AU: f_00AE3A(); return true;
    case 0x00AE5CU: f_00AE5C(); return true;
    case 0x00AF00U: f_00AF00(); return true;
    case 0x00AF16U: f_00AF16(); return true;
    case 0x00AF36U: f_00AF36(); return true;
    case 0x00AF76U: f_00AF76(); return true;
    case 0x00AFB8U: f_00AFB8(); return true;
    case 0x00AFC2U: f_00AFC2(); return true;
    case 0x00AFE6U: f_00AFE6(); return true;
    case 0x00B048U: f_00B048(); return true;
    case 0x00B066U: f_00B066(); return true;
    case 0x00B146U: f_00B146(); return true;
    case 0x00B164U: f_00B164(); return true;
    case 0x00B19AU: f_00B19A(); return true;
    case 0x00B2C2U: f_00B2C2(); return true;
    case 0x00B2D6U: f_00B2D6(); return true;
    case 0x00B328U: f_00B328(); return true;
    case 0x00B3DAU: f_00B3DA(); return true;
    case 0x00B3FEU: f_00B3FE(); return true;
    case 0x00B4A4U: f_00B4A4(); return true;
    case 0x00B4D0U: f_00B4D0(); return true;
    case 0x00B50EU: f_00B50E(); return true;
    case 0x00B51CU: f_00B51C(); return true;
    case 0x00B5ACU: f_00B5AC(); return true;
    case 0x00B5C8U: f_00B5C8(); return true;
    case 0x00B608U: f_00B608(); return true;
    case 0x00B648U: f_00B648(); return true;
    case 0x00B6F0U: f_00B6F0(); return true;
    case 0x00B798U: f_00B798(); return true;
    case 0x00B840U: f_00B840(); return true;
    case 0x00B8CCU: f_00B8CC(); return true;
    case 0x00B976U: f_00B976(); return true;
    case 0x00B986U: f_00B986(); return true;
    case 0x00B9D4U: f_00B9D4(); return true;
    case 0x00B9F0U: f_00B9F0(); return true;
    case 0x00BA2CU: f_00BA2C(); return true;
    case 0x00BA4AU: f_00BA4A(); return true;
    case 0x00BA60U: f_00BA60(); return true;
    case 0x00BA78U: f_00BA78(); return true;
    case 0x00BA8EU: f_00BA8E(); return true;
    case 0x00BAA6U: f_00BAA6(); return true;
    case 0x00BAC6U: f_00BAC6(); return true;
    case 0x00BADEU: f_00BADE(); return true;
    case 0x00BAFCU: f_00BAFC(); return true;
    case 0x00CD08U: f_00CD08(); return true;
    case 0x00CD82U: f_00CD82(); return true;
    case 0x00CDCAU: f_00CDCA(); return true;
    case 0x00CDFCU: f_00CDFC(); return true;
    case 0x00CE20U: f_00CE20(); return true;
    case 0x00D0F2U: f_00D0F2(); return true;
    case 0x00D154U: f_00D154(); return true;
    case 0x00D16CU: f_00D16C(); return true;
    case 0x00D1B8U: f_00D1B8(); return true;
    case 0x00D21CU: f_00D21C(); return true;
    case 0x00D252U: f_00D252(); return true;
    case 0x00D268U: f_00D268(); return true;
    case 0x00D2E6U: f_00D2E6(); return true;
    case 0x00D2FCU: f_00D2FC(); return true;
    case 0x00D370U: f_00D370(); return true;
    case 0x00D3A6U: f_00D3A6(); return true;
    case 0x00D3F8U: f_00D3F8(); return true;
    case 0x00D448U: f_00D448(); return true;
    case 0x00D45EU: f_00D45E(); return true;
    case 0x00D4CCU: f_00D4CC(); return true;
    case 0x00D500U: f_00D500(); return true;
    case 0x00D556U: f_00D556(); return true;
    case 0x00D576U: f_00D576(); return true;
    case 0x00D58EU: f_00D58E(); return true;
    case 0x00D5F0U: f_00D5F0(); return true;
    case 0x00D5F8U: f_00D5F8(); return true;
    case 0x00D872U: f_00D872(); return true;
    case 0x00D8E0U: f_00D8E0(); return true;
    case 0x00D94CU: f_00D94C(); return true;
    case 0x00D982U: f_00D982(); return true;
    case 0x00D9B6U: f_00D9B6(); return true;
    case 0x00D9C2U: f_00D9C2(); return true;
    case 0x00D9C8U: f_00D9C8(); return true;
    case 0x00DA6EU: f_00DA6E(); return true;
    case 0x00DABAU: f_00DABA(); return true;
    case 0x00DB06U: f_00DB06(); return true;
    case 0x00DB64U: f_00DB64(); return true;
    case 0x00DC44U: f_00DC44(); return true;
    case 0x00DD24U: f_00DD24(); return true;
    case 0x00DDEEU: f_00DDEE(); return true;
    case 0x00DE7AU: f_00DE7A(); return true;
    case 0x00DF00U: f_00DF00(); return true;
    case 0x00DFB0U: f_00DFB0(); return true;
    case 0x00E00AU: f_00E00A(); return true;
    case 0x00E032U: f_00E032(); return true;
    case 0x00E078U: f_00E078(); return true;
    case 0x00E682U: f_00E682(); return true;
    case 0x00E6AAU: f_00E6AA(); return true;
    case 0x00E6C2U: f_00E6C2(); return true;
    case 0x00E6EAU: f_00E6EA(); return true;
    case 0x00E742U: f_00E742(); return true;
    case 0x00E75EU: f_00E75E(); return true;
    case 0x00E780U: f_00E780(); return true;
    case 0x00E7A8U: f_00E7A8(); return true;
    case 0x00E7D6U: f_00E7D6(); return true;
    case 0x00E7F8U: f_00E7F8(); return true;
    case 0x00E81CU: f_00E81C(); return true;
    case 0x00E83EU: f_00E83E(); return true;
    case 0x00E852U: f_00E852(); return true;
    case 0x00E85CU: f_00E85C(); return true;
    case 0x00E890U: f_00E890(); return true;
    case 0x00E8BCU: f_00E8BC(); return true;
    case 0x00E8DCU: f_00E8DC(); return true;
    case 0x00E91AU: f_00E91A(); return true;
    case 0x00E9CEU: f_00E9CE(); return true;
    case 0x00EA12U: f_00EA12(); return true;
    case 0x00EA34U: f_00EA34(); return true;
    case 0x00EA3EU: f_00EA3E(); return true;
    case 0x00EA72U: f_00EA72(); return true;
    case 0x00EAB2U: f_00EAB2(); return true;
    case 0x00EAD4U: f_00EAD4(); return true;
    case 0x00EAEAU: f_00EAEA(); return true;
    case 0x00EB0CU: f_00EB0C(); return true;
    case 0x00EB84U: f_00EB84(); return true;
    case 0x00EB94U: f_00EB94(); return true;
    case 0x00EBACU: f_00EBAC(); return true;
    case 0x00EBC4U: f_00EBC4(); return true;
    case 0x00EBFEU: f_00EBFE(); return true;
    case 0x00EC16U: f_00EC16(); return true;
    case 0x00EC2EU: f_00EC2E(); return true;
    case 0x00EC68U: f_00EC68(); return true;
    case 0x00EC9CU: f_00EC9C(); return true;
    case 0x00ECBEU: f_00ECBE(); return true;
    case 0x00ECE2U: f_00ECE2(); return true;
    case 0x00ED04U: f_00ED04(); return true;
    case 0x00ED1CU: f_00ED1C(); return true;
    case 0x00ED34U: f_00ED34(); return true;
    case 0x00ED6EU: f_00ED6E(); return true;
    case 0x00ED86U: f_00ED86(); return true;
    case 0x00ED9EU: f_00ED9E(); return true;
    case 0x00EDD8U: f_00EDD8(); return true;
    case 0x00EDFAU: f_00EDFA(); return true;
    case 0x00EE1CU: f_00EE1C(); return true;
    case 0x00EE50U: f_00EE50(); return true;
    case 0x00EE84U: f_00EE84(); return true;
    case 0x00EEC0U: f_00EEC0(); return true;
    case 0x00EEDCU: f_00EEDC(); return true;
    case 0x00EF02U: f_00EF02(); return true;
    case 0x00EF1AU: f_00EF1A(); return true;
    case 0x00EF32U: f_00EF32(); return true;
    case 0x00EF7CU: f_00EF7C(); return true;
    case 0x00EF94U: f_00EF94(); return true;
    case 0x00EFACU: f_00EFAC(); return true;
    case 0x00EFC6U: f_00EFC6(); return true;
    case 0x00EFEAU: f_00EFEA(); return true;
    case 0x00F008U: f_00F008(); return true;
    case 0x00F02AU: f_00F02A(); return true;
    case 0x00F04EU: f_00F04E(); return true;
    case 0x00F070U: f_00F070(); return true;
    case 0x00F088U: f_00F088(); return true;
    case 0x00F0A0U: f_00F0A0(); return true;
    case 0x00F0DEU: f_00F0DE(); return true;
    case 0x00F0F6U: f_00F0F6(); return true;
    case 0x00F10EU: f_00F10E(); return true;
    case 0x00F14CU: f_00F14C(); return true;
    case 0x00F180U: f_00F180(); return true;
    case 0x00F19CU: f_00F19C(); return true;
    case 0x00F1C4U: f_00F1C4(); return true;
    case 0x00F1DAU: f_00F1DA(); return true;
    case 0x00F1F2U: f_00F1F2(); return true;
    case 0x00F22AU: f_00F22A(); return true;
    case 0x00F246U: f_00F246(); return true;
    case 0x00F27CU: f_00F27C(); return true;
    case 0x00F292U: f_00F292(); return true;
    case 0x00F2B4U: f_00F2B4(); return true;
    case 0x00F2DCU: f_00F2DC(); return true;
    case 0x00F304U: f_00F304(); return true;
    case 0x00F32CU: f_00F32C(); return true;
    case 0x00F354U: f_00F354(); return true;
    case 0x00F398U: f_00F398(); return true;
    case 0x0103CAU: f_0103CA(); return true;
    case 0x0103E6U: f_0103E6(); return true;
    case 0x0104B0U: f_0104B0(); return true;
    case 0x010562U: f_010562(); return true;
    case 0x01059EU: f_01059E(); return true;
    case 0x0105C2U: f_0105C2(); return true;
    case 0x010652U: f_010652(); return true;
    case 0x0106A4U: f_0106A4(); return true;
    case 0x0106AAU: f_0106AA(); return true;
    case 0x010712U: f_010712(); return true;
    case 0x0107A2U: f_0107A2(); return true;
    case 0x010832U: f_010832(); return true;
    case 0x010898U: f_010898(); return true;
    case 0x0108BAU: f_0108BA(); return true;
    case 0x010958U: f_010958(); return true;
    case 0x0109C4U: f_0109C4(); return true;
    case 0x0109F8U: f_0109F8(); return true;
    case 0x010A54U: f_010A54(); return true;
    case 0x010A6CU: f_010A6C(); return true;
    case 0x010AD0U: f_010AD0(); return true;
    case 0x010AF2U: f_010AF2(); return true;
    case 0x010B90U: f_010B90(); return true;
    case 0x010C0CU: f_010C0C(); return true;
    case 0x010C3CU: f_010C3C(); return true;
    case 0x010CCCU: f_010CCC(); return true;
    case 0x010D2CU: f_010D2C(); return true;
    case 0x011048U: f_011048(); return true;
    case 0x0110B0U: f_0110B0(); return true;
    case 0x0110C4U: f_0110C4(); return true;
    case 0x01116CU: f_01116C(); return true;
    case 0x0111A0U: f_0111A0(); return true;
    case 0x0111B6U: f_0111B6(); return true;
    case 0x0111E4U: f_0111E4(); return true;
    case 0x01121EU: f_01121E(); return true;
    case 0x011292U: f_011292(); return true;
    case 0x011348U: f_011348(); return true;
    case 0x011370U: f_011370(); return true;
    case 0x0113A2U: f_0113A2(); return true;
    case 0x0113B2U: f_0113B2(); return true;
    case 0x01141EU: f_01141E(); return true;
    case 0x0114CCU: f_0114CC(); return true;
    case 0x0114FEU: f_0114FE(); return true;
    case 0x011556U: f_011556(); return true;
    case 0x011592U: f_011592(); return true;
    case 0x0115B6U: f_0115B6(); return true;
    case 0x011604U: f_011604(); return true;
    case 0x011678U: f_011678(); return true;
    case 0x011768U: f_011768(); return true;
    case 0x0117D4U: f_0117D4(); return true;
    case 0x01186CU: f_01186C(); return true;
    case 0x011900U: f_011900(); return true;
    case 0x011AD6U: f_011AD6(); return true;
    case 0x011B44U: f_011B44(); return true;
    case 0x011C4AU: f_011C4A(); return true;
    case 0x011CA2U: f_011CA2(); return true;
    case 0x011CC8U: f_011CC8(); return true;
    case 0x011D18U: f_011D18(); return true;
    case 0x011D54U: f_011D54(); return true;
    case 0x011DBAU: f_011DBA(); return true;
    case 0x011E20U: f_011E20(); return true;
    case 0x011E60U: f_011E60(); return true;
    case 0x011ED6U: f_011ED6(); return true;
    case 0x011F30U: f_011F30(); return true;
    case 0x011F82U: f_011F82(); return true;
    case 0x011FFCU: f_011FFC(); return true;
    case 0x012084U: f_012084(); return true;
    case 0x012088U: f_012088(); return true;
    case 0x012192U: f_012192(); return true;
    case 0x012368U: f_012368(); return true;
    case 0x012392U: f_012392(); return true;
    case 0x0123AAU: f_0123AA(); return true;
    case 0x0123D4U: f_0123D4(); return true;
    case 0x0123DCU: f_0123DC(); return true;
    case 0x012400U: f_012400(); return true;
    case 0x012428U: f_012428(); return true;
    case 0x012450U: f_012450(); return true;
    case 0x01249AU: f_01249A(); return true;
    case 0x012518U: f_012518(); return true;
    case 0x01252CU: f_01252C(); return true;
    case 0x012540U: f_012540(); return true;
    case 0x01256EU: f_01256E(); return true;
    case 0x012582U: f_012582(); return true;
    case 0x0125BCU: f_0125BC(); return true;
    case 0x0125EAU: f_0125EA(); return true;
    case 0x012602U: f_012602(); return true;
    case 0x01261AU: f_01261A(); return true;
    case 0x012632U: f_012632(); return true;
    case 0x01264AU: f_01264A(); return true;
    case 0x012810U: f_012810(); return true;
    case 0x012868U: f_012868(); return true;
    case 0x014438U: f_014438(); return true;
    case 0x01448AU: f_01448A(); return true;
    case 0x0144C0U: f_0144C0(); return true;
    case 0x0144E0U: f_0144E0(); return true;
    case 0x0144F8U: f_0144F8(); return true;
    case 0x014560U: f_014560(); return true;
    case 0x014596U: f_014596(); return true;
    case 0x0145CEU: f_0145CE(); return true;
    case 0x0148CCU: f_0148CC(); return true;
    case 0x0148D6U: f_0148D6(); return true;
    case 0x014980U: f_014980(); return true;
    case 0x014996U: f_014996(); return true;
    case 0x0149E0U: f_0149E0(); return true;
    case 0x014A62U: f_014A62(); return true;
    case 0x014ABAU: f_014ABA(); return true;
    case 0x014AF8U: f_014AF8(); return true;
    case 0x014B20U: f_014B20(); return true;
    case 0x014B44U: f_014B44(); return true;
    case 0x014B66U: f_014B66(); return true;
    case 0x014B9EU: f_014B9E(); return true;
    case 0x014BC0U: f_014BC0(); return true;
    case 0x014BD6U: f_014BD6(); return true;
    case 0x014C4CU: f_014C4C(); return true;
    case 0x014C62U: f_014C62(); return true;
    case 0x014C84U: f_014C84(); return true;
    case 0x014CA0U: f_014CA0(); return true;
    case 0x014CC2U: f_014CC2(); return true;
    case 0x014CD8U: f_014CD8(); return true;
    case 0x014CF4U: f_014CF4(); return true;
    case 0x014D2AU: f_014D2A(); return true;
    case 0x014D3CU: f_014D3C(); return true;
    case 0x014D72U: f_014D72(); return true;
    case 0x014D84U: f_014D84(); return true;
    case 0x014DB6U: f_014DB6(); return true;
    case 0x014DD4U: f_014DD4(); return true;
    case 0x014E04U: f_014E04(); return true;
    case 0x015854U: f_015854(); return true;
    case 0x015A48U: f_015A48(); return true;
    case 0x015D0AU: f_015D0A(); return true;
    case 0x015D1CU: f_015D1C(); return true;
    case 0x015D78U: f_015D78(); return true;
    case 0x015D8EU: f_015D8E(); return true;
    case 0x015DB2U: f_015DB2(); return true;
    case 0x015E0CU: f_015E0C(); return true;
    case 0x015E54U: f_015E54(); return true;
    case 0x015E72U: f_015E72(); return true;
    case 0x015E84U: f_015E84(); return true;
    case 0x015E8CU: f_015E8C(); return true;
    case 0x015EDEU: f_015EDE(); return true;
    case 0x015F42U: f_015F42(); return true;
    case 0x01600EU: f_01600E(); return true;
    case 0x01606CU: f_01606C(); return true;
    case 0x016146U: f_016146(); return true;
    case 0x016192U: f_016192(); return true;
    case 0x0161E0U: f_0161E0(); return true;
    case 0x01623EU: f_01623E(); return true;
    case 0x0162DEU: f_0162DE(); return true;
    case 0x01632AU: f_01632A(); return true;
    case 0x01637CU: f_01637C(); return true;
    case 0x01639CU: f_01639C(); return true;
    case 0x0163DEU: f_0163DE(); return true;
    case 0x016416U: f_016416(); return true;
    case 0x01645CU: f_01645C(); return true;
    case 0x016472U: f_016472(); return true;
    case 0x0164C2U: f_0164C2(); return true;
    case 0x0164E2U: f_0164E2(); return true;
    case 0x016524U: f_016524(); return true;
    case 0x01654EU: f_01654E(); return true;
    case 0x016594U: f_016594(); return true;
    case 0x0165B4U: f_0165B4(); return true;
    case 0x016608U: f_016608(); return true;
    case 0x016660U: f_016660(); return true;
    case 0x0166FCU: f_0166FC(); return true;
    case 0x0167BEU: f_0167BE(); return true;
    case 0x01685CU: f_01685C(); return true;
    case 0x0168DAU: f_0168DA(); return true;
    case 0x0168FCU: f_0168FC(); return true;
    case 0x016976U: f_016976(); return true;
    case 0x0169B0U: f_0169B0(); return true;
    case 0x016A68U: f_016A68(); return true;
    case 0x016AAAU: f_016AAA(); return true;
    case 0x016AF4U: f_016AF4(); return true;
    case 0x016BC4U: f_016BC4(); return true;
    case 0x016CBCU: f_016CBC(); return true;
    case 0x016D3AU: f_016D3A(); return true;
    case 0x016D5CU: f_016D5C(); return true;
    case 0x016E1AU: f_016E1A(); return true;
    case 0x016E54U: f_016E54(); return true;
    case 0x016F92U: f_016F92(); return true;
    case 0x016FD4U: f_016FD4(); return true;
    case 0x01708AU: f_01708A(); return true;
    case 0x0170F0U: f_0170F0(); return true;
    case 0x01712CU: f_01712C(); return true;
    case 0x017188U: f_017188(); return true;
    case 0x0171B4U: f_0171B4(); return true;
    case 0x0171D6U: f_0171D6(); return true;
    case 0x01722AU: f_01722A(); return true;
    case 0x017292U: f_017292(); return true;
    case 0x0172ECU: f_0172EC(); return true;
    case 0x017342U: f_017342(); return true;
    case 0x017398U: f_017398(); return true;
    case 0x01741EU: f_01741E(); return true;
    case 0x01745CU: f_01745C(); return true;
    case 0x0174A8U: f_0174A8(); return true;
    case 0x01750AU: f_01750A(); return true;
    case 0x01757EU: f_01757E(); return true;
    case 0x01760EU: f_01760E(); return true;
    case 0x017624U: f_017624(); return true;
    case 0x017652U: f_017652(); return true;
    case 0x01766CU: f_01766C(); return true;
    case 0x0176D0U: f_0176D0(); return true;
    case 0x01770AU: f_01770A(); return true;
    case 0x01773EU: f_01773E(); return true;
    case 0x017744U: f_017744(); return true;
    case 0x017772U: f_017772(); return true;
    case 0x017788U: f_017788(); return true;
    case 0x017796U: f_017796(); return true;
    case 0x0177CAU: f_0177CA(); return true;
    case 0x0177ECU: f_0177EC(); return true;
    case 0x01781AU: f_01781A(); return true;
    case 0x017830U: f_017830(); return true;
    case 0x017866U: f_017866(); return true;
    case 0x0178C8U: f_0178C8(); return true;
    case 0x017E4AU: f_017E4A(); return true;
    case 0x017EDAU: f_017EDA(); return true;
    case 0x017F30U: f_017F30(); return true;
    case 0x017F7CU: f_017F7C(); return true;
    case 0x017F94U: f_017F94(); return true;
    case 0x017FB6U: f_017FB6(); return true;
    case 0x017FE2U: f_017FE2(); return true;
    case 0x0181E0U: f_0181E0(); return true;
    case 0x01821CU: f_01821C(); return true;
    case 0x018234U: f_018234(); return true;
    case 0x0182FCU: f_0182FC(); return true;
    case 0x0183E4U: f_0183E4(); return true;
    case 0x01840EU: f_01840E(); return true;
    case 0x01843EU: f_01843E(); return true;
    case 0x01850CU: f_01850C(); return true;
    case 0x018572U: f_018572(); return true;
    case 0x018626U: f_018626(); return true;
    case 0x0186A6U: f_0186A6(); return true;
    case 0x018766U: f_018766(); return true;
    case 0x01879CU: f_01879C(); return true;
    case 0x0187B4U: f_0187B4(); return true;
    case 0x018804U: f_018804(); return true;
    case 0x018820U: f_018820(); return true;
    case 0x01886CU: f_01886C(); return true;
    case 0x0188A8U: f_0188A8(); return true;
    case 0x0188E4U: f_0188E4(); return true;
    case 0x01891CU: f_01891C(); return true;
    case 0x018958U: f_018958(); return true;
    case 0x018990U: f_018990(); return true;
    case 0x0189CCU: f_0189CC(); return true;
    case 0x018A74U: f_018A74(); return true;
    case 0x018ACAU: f_018ACA(); return true;
    case 0x01D7A2U: f_01D7A2(); return true;
    case 0x01D7D0U: f_01D7D0(); return true;
    case 0x01D7EEU: f_01D7EE(); return true;
    case 0x01D806U: f_01D806(); return true;
    case 0x01D834U: f_01D834(); return true;
    case 0x01D852U: f_01D852(); return true;
    case 0x01D86AU: f_01D86A(); return true;
    case 0x01D898U: f_01D898(); return true;
    case 0x01D8FAU: f_01D8FA(); return true;
    case 0x01D938U: f_01D938(); return true;
    case 0x01D9B0U: f_01D9B0(); return true;
    case 0x01D9DCU: f_01D9DC(); return true;
    case 0x01D9F6U: f_01D9F6(); return true;
    case 0x01DA1CU: f_01DA1C(); return true;
    case 0x01DA28U: f_01DA28(); return true;
    case 0x01DA54U: f_01DA54(); return true;
    case 0x01DA6EU: f_01DA6E(); return true;
    case 0x01DA94U: f_01DA94(); return true;
    case 0x01DAA0U: f_01DAA0(); return true;
    case 0x01DACCU: f_01DACC(); return true;
    case 0x01DAE6U: f_01DAE6(); return true;
    case 0x01DB0CU: f_01DB0C(); return true;
    case 0x01DB18U: f_01DB18(); return true;
    case 0x01DB44U: f_01DB44(); return true;
    case 0x01DB66U: f_01DB66(); return true;
    case 0x01DB8CU: f_01DB8C(); return true;
    case 0x01DBBEU: f_01DBBE(); return true;
    case 0x01DC60U: f_01DC60(); return true;
    case 0x01DC82U: f_01DC82(); return true;
    case 0x01DC96U: f_01DC96(); return true;
    case 0x01DCA0U: f_01DCA0(); return true;
    case 0x01DCD0U: f_01DCD0(); return true;
    case 0x01DCEEU: f_01DCEE(); return true;
    case 0x01DD18U: f_01DD18(); return true;
    case 0x01DD7AU: f_01DD7A(); return true;
    case 0x01DDDAU: f_01DDDA(); return true;
    case 0x01DE40U: f_01DE40(); return true;
    case 0x01DE94U: f_01DE94(); return true;
    case 0x01DEC6U: f_01DEC6(); return true;
    case 0x01DEFCU: f_01DEFC(); return true;
    case 0x01DF4AU: f_01DF4A(); return true;
    case 0x01DF62U: f_01DF62(); return true;
    case 0x01DF9AU: f_01DF9A(); return true;
    case 0x01DFC2U: f_01DFC2(); return true;
    case 0x01DFFCU: f_01DFFC(); return true;
    case 0x01E018U: f_01E018(); return true;
    case 0x01E050U: f_01E050(); return true;
    case 0x01E080U: f_01E080(); return true;
    case 0x01E0C2U: f_01E0C2(); return true;
    case 0x01E0F2U: f_01E0F2(); return true;
    case 0x01E14CU: f_01E14C(); return true;
    case 0x01E176U: f_01E176(); return true;
    case 0x01E18CU: f_01E18C(); return true;
    case 0x01E1E6U: f_01E1E6(); return true;
    case 0x01E1FCU: f_01E1FC(); return true;
    case 0x01E21CU: f_01E21C(); return true;
    case 0x01E25CU: f_01E25C(); return true;
    case 0x01E282U: f_01E282(); return true;
    case 0x01E2BAU: f_01E2BA(); return true;
    case 0x01E2EAU: f_01E2EA(); return true;
    case 0x01E346U: f_01E346(); return true;
    case 0x01E392U: f_01E392(); return true;
    case 0x01E3BAU: f_01E3BA(); return true;
    case 0x01E3D0U: f_01E3D0(); return true;
    case 0x01E448U: f_01E448(); return true;
    case 0x01E480U: f_01E480(); return true;
    case 0x01E49CU: f_01E49C(); return true;
    case 0x01E4C0U: f_01E4C0(); return true;
    case 0x01E4DCU: f_01E4DC(); return true;
    case 0x01E4FCU: f_01E4FC(); return true;
    case 0x01E512U: f_01E512(); return true;
    case 0x01E56EU: f_01E56E(); return true;
    case 0x01E584U: f_01E584(); return true;
    case 0x01E5A4U: f_01E5A4(); return true;
    case 0x01E5BAU: f_01E5BA(); return true;
    case 0x01E624U: f_01E624(); return true;
    case 0x01E654U: f_01E654(); return true;
    case 0x01E6DAU: f_01E6DA(); return true;
    case 0x01E712U: f_01E712(); return true;
    case 0x01E730U: f_01E730(); return true;
    case 0x01E772U: f_01E772(); return true;
    case 0x01E7B0U: f_01E7B0(); return true;
    case 0x01E7F2U: f_01E7F2(); return true;
    case 0x01E826U: f_01E826(); return true;
    case 0x01E87AU: f_01E87A(); return true;
    case 0x01E89CU: f_01E89C(); return true;
    case 0x01E8CEU: f_01E8CE(); return true;
    case 0x01E906U: f_01E906(); return true;
    case 0x01E95CU: f_01E95C(); return true;
    case 0x01E970U: f_01E970(); return true;
    case 0x01E9A0U: f_01E9A0(); return true;
    case 0x01E9CCU: f_01E9CC(); return true;
    case 0x01EA3AU: f_01EA3A(); return true;
    case 0x01EA50U: f_01EA50(); return true;
    case 0x01EA7CU: f_01EA7C(); return true;
    case 0x01EA9EU: f_01EA9E(); return true;
    case 0x01EACEU: f_01EACE(); return true;
    case 0x01EB10U: f_01EB10(); return true;
    case 0x01EB40U: f_01EB40(); return true;
    case 0x01EB82U: f_01EB82(); return true;
    case 0x01EBDCU: f_01EBDC(); return true;
    case 0x01EC1EU: f_01EC1E(); return true;
    case 0x01EC58U: f_01EC58(); return true;
    case 0x01EC88U: f_01EC88(); return true;
    case 0x01EC9EU: f_01EC9E(); return true;
    case 0x01ECBAU: f_01ECBA(); return true;
    case 0x01ECF0U: f_01ECF0(); return true;
    case 0x01EF1CU: f_01EF1C(); return true;
    case 0x01EFBCU: f_01EFBC(); return true;
    case 0x01EFEAU: f_01EFEA(); return true;
    case 0x01F030U: f_01F030(); return true;
    case 0x01F060U: f_01F060(); return true;
    case 0x01F174U: f_01F174(); return true;
    case 0x01F1CAU: f_01F1CA(); return true;
    case 0x01F1E6U: f_01F1E6(); return true;
    case 0x01F244U: f_01F244(); return true;
    case 0x01F29CU: f_01F29C(); return true;
    case 0x01F2E2U: f_01F2E2(); return true;
    case 0x01F32AU: f_01F32A(); return true;
    case 0x01F342U: f_01F342(); return true;
    case 0x01F352U: f_01F352(); return true;
    case 0x01F3BEU: f_01F3BE(); return true;
    case 0x01F3CAU: f_01F3CA(); return true;
    case 0x01F404U: f_01F404(); return true;
    case 0x01F416U: f_01F416(); return true;
    case 0x01F462U: f_01F462(); return true;
    case 0x01F484U: f_01F484(); return true;
    case 0x01F490U: f_01F490(); return true;
    case 0x01F4AEU: f_01F4AE(); return true;
    case 0x01F4BAU: f_01F4BA(); return true;
    case 0x01F4C6U: f_01F4C6(); return true;
    case 0x01F4D2U: f_01F4D2(); return true;
    case 0x01F4DEU: f_01F4DE(); return true;
    case 0x01F4EAU: f_01F4EA(); return true;
    case 0x01F4F6U: f_01F4F6(); return true;
    case 0x01F502U: f_01F502(); return true;
    case 0x01F50EU: f_01F50E(); return true;
    case 0x01F51AU: f_01F51A(); return true;
    case 0x01F526U: f_01F526(); return true;
    case 0x01F532U: f_01F532(); return true;
    case 0x01F53EU: f_01F53E(); return true;
    case 0x01F54AU: f_01F54A(); return true;
    case 0x01F556U: f_01F556(); return true;
    case 0x01F562U: f_01F562(); return true;
    case 0x01F56EU: f_01F56E(); return true;
    case 0x01F57AU: f_01F57A(); return true;
    case 0x01F586U: f_01F586(); return true;
    case 0x01F592U: f_01F592(); return true;
    case 0x01F59EU: f_01F59E(); return true;
    case 0x01F5AAU: f_01F5AA(); return true;
    case 0x01F5B6U: f_01F5B6(); return true;
    case 0x01F5C2U: f_01F5C2(); return true;
    case 0x01F5CEU: f_01F5CE(); return true;
    case 0x01F5DAU: f_01F5DA(); return true;
    case 0x01F5E6U: f_01F5E6(); return true;
    case 0x01F5F2U: f_01F5F2(); return true;
    case 0x01F5FEU: f_01F5FE(); return true;
    case 0x01F60AU: f_01F60A(); return true;
    case 0x01F616U: f_01F616(); return true;
    case 0x01F622U: f_01F622(); return true;
    case 0x01F62EU: f_01F62E(); return true;
    case 0x01F6D0U: f_01F6D0(); return true;
    case 0x01F77AU: f_01F77A(); return true;
    case 0x01F7FEU: f_01F7FE(); return true;
    case 0x020958U: f_020958(); return true;
    case 0x020A58U: f_020A58(); return true;
    case 0x020ABAU: f_020ABA(); return true;
    case 0x020AE4U: f_020AE4(); return true;
    case 0x020B04U: f_020B04(); return true;
    case 0x020B46U: f_020B46(); return true;
    case 0x020BBAU: f_020BBA(); return true;
    case 0x020C10U: f_020C10(); return true;
    case 0x020C90U: f_020C90(); return true;
    case 0x020CDEU: f_020CDE(); return true;
    case 0x020DAEU: f_020DAE(); return true;
    case 0x020E10U: f_020E10(); return true;
    case 0x020E3AU: f_020E3A(); return true;
    case 0x020E5AU: f_020E5A(); return true;
    case 0x020EA4U: f_020EA4(); return true;
    case 0x020F48U: f_020F48(); return true;
    case 0x020F88U: f_020F88(); return true;
    case 0x020FAAU: f_020FAA(); return true;
    case 0x020FBAU: f_020FBA(); return true;
    case 0x021004U: f_021004(); return true;
    case 0x021046U: f_021046(); return true;
    case 0x021086U: f_021086(); return true;
    case 0x0210AEU: f_0210AE(); return true;
    case 0x021106U: f_021106(); return true;
    case 0x02113AU: f_02113A(); return true;
    case 0x021158U: f_021158(); return true;
    case 0x021176U: f_021176(); return true;
    case 0x0211CEU: f_0211CE(); return true;
    case 0x0211FCU: f_0211FC(); return true;
    case 0x021244U: f_021244(); return true;
    case 0x02124AU: f_02124A(); return true;
    case 0x02132CU: f_02132C(); return true;
    case 0x0213ACU: f_0213AC(); return true;
    case 0x0213BEU: f_0213BE(); return true;
    case 0x0213EEU: f_0213EE(); return true;
    case 0x021400U: f_021400(); return true;
    case 0x02145EU: f_02145E(); return true;
    case 0x021478U: f_021478(); return true;
    case 0x0214ACU: f_0214AC(); return true;
    case 0x0214C6U: f_0214C6(); return true;
    case 0x021504U: f_021504(); return true;
    case 0x021524U: f_021524(); return true;
    case 0x021546U: f_021546(); return true;
    case 0x021576U: f_021576(); return true;
    case 0x0215E0U: f_0215E0(); return true;
    case 0x021642U: f_021642(); return true;
    case 0x02168AU: f_02168A(); return true;
    case 0x021692U: f_021692(); return true;
    case 0x021786U: f_021786(); return true;
    case 0x0217B6U: f_0217B6(); return true;
    case 0x0217CEU: f_0217CE(); return true;
    case 0x02185AU: f_02185A(); return true;
    case 0x0218D4U: f_0218D4(); return true;
    case 0x0218ECU: f_0218EC(); return true;
    case 0x021940U: f_021940(); return true;
    case 0x021986U: f_021986(); return true;
    case 0x021998U: f_021998(); return true;
    case 0x021B2CU: f_021B2C(); return true;
    case 0x021B44U: f_021B44(); return true;
    case 0x021B98U: f_021B98(); return true;
    case 0x021BDEU: f_021BDE(); return true;
    case 0x021BF0U: f_021BF0(); return true;
    case 0x021C7EU: f_021C7E(); return true;
    case 0x021CA0U: f_021CA0(); return true;
    case 0x023114U: f_023114(); return true;
    case 0x0231AEU: f_0231AE(); return true;
    case 0x0231D8U: f_0231D8(); return true;
    case 0x0231ECU: f_0231EC(); return true;
    case 0x023210U: f_023210(); return true;
    case 0x023230U: f_023230(); return true;
    case 0x023268U: f_023268(); return true;
    case 0x02326EU: f_02326E(); return true;
    case 0x02328AU: f_02328A(); return true;
    case 0x023290U: f_023290(); return true;
    case 0x0232A6U: f_0232A6(); return true;
    case 0x0232B0U: f_0232B0(); return true;
    case 0x0232C6U: f_0232C6(); return true;
    case 0x0232ECU: f_0232EC(); return true;
    case 0x023318U: f_023318(); return true;
    case 0x023336U: f_023336(); return true;
    case 0x02335EU: f_02335E(); return true;
    case 0x02337CU: f_02337C(); return true;
    case 0x02339CU: f_02339C(); return true;
    case 0x0233BEU: f_0233BE(); return true;
    case 0x0233D0U: f_0233D0(); return true;
    case 0x0233ECU: f_0233EC(); return true;
    case 0x023410U: f_023410(); return true;
    case 0x02344EU: f_02344E(); return true;
    case 0x02348CU: f_02348C(); return true;
    case 0x02349CU: f_02349C(); return true;
    case 0x0234AEU: f_0234AE(); return true;
    case 0x0234C4U: f_0234C4(); return true;
    case 0x0234E8U: f_0234E8(); return true;
    case 0x023568U: f_023568(); return true;
    case 0x0235A6U: f_0235A6(); return true;
    case 0x0235B6U: f_0235B6(); return true;
    case 0x0235C8U: f_0235C8(); return true;
    case 0x0235E4U: f_0235E4(); return true;
    case 0x023610U: f_023610(); return true;
    case 0x02362EU: f_02362E(); return true;
    case 0x023652U: f_023652(); return true;
    case 0x023690U: f_023690(); return true;
    case 0x0236CAU: f_0236CA(); return true;
    case 0x0236DAU: f_0236DA(); return true;
    case 0x0237CAU: f_0237CA(); return true;
    case 0x0238B6U: f_0238B6(); return true;
    case 0x0238C0U: f_0238C0(); return true;
    case 0x0238D6U: f_0238D6(); return true;
    case 0x023902U: f_023902(); return true;
    case 0x023934U: f_023934(); return true;
    case 0x023948U: f_023948(); return true;
    case 0x023970U: f_023970(); return true;
    case 0x023978U: f_023978(); return true;
    case 0x023980U: f_023980(); return true;
    case 0x0239FAU: f_0239FA(); return true;
    case 0x023AFEU: f_023AFE(); return true;
    case 0x023B42U: f_023B42(); return true;
    case 0x023B48U: f_023B48(); return true;
    case 0x023B74U: f_023B74(); return true;
    case 0x023B7AU: f_023B7A(); return true;
    case 0x023BD8U: f_023BD8(); return true;
    case 0x023C64U: f_023C64(); return true;
    case 0x023CB2U: f_023CB2(); return true;
    case 0x023CECU: f_023CEC(); return true;
    case 0x023D5AU: f_023D5A(); return true;
    case 0x023D94U: f_023D94(); return true;
    case 0x023DB0U: f_023DB0(); return true;
    case 0x023DCEU: f_023DCE(); return true;
    case 0x023E60U: f_023E60(); return true;
    case 0x023F8AU: f_023F8A(); return true;
    case 0x023F94U: f_023F94(); return true;
    case 0x023FB0U: f_023FB0(); return true;
    case 0x024014U: f_024014(); return true;
    case 0x024062U: f_024062(); return true;
    case 0x024082U: f_024082(); return true;
    case 0x0240C2U: f_0240C2(); return true;
    case 0x024102U: f_024102(); return true;
    case 0x02416AU: f_02416A(); return true;
    case 0x024196U: f_024196(); return true;
    case 0x0241ACU: f_0241AC(); return true;
    case 0x024254U: f_024254(); return true;
    case 0x024266U: f_024266(); return true;
    case 0x0242CAU: f_0242CA(); return true;
    case 0x0242F2U: f_0242F2(); return true;
    case 0x024306U: f_024306(); return true;
    case 0x02431AU: f_02431A(); return true;
    case 0x024364U: f_024364(); return true;
    case 0x024382U: f_024382(); return true;
    case 0x0243C6U: f_0243C6(); return true;
    case 0x02440CU: f_02440C(); return true;
    case 0x024426U: f_024426(); return true;
    case 0x024498U: f_024498(); return true;
    case 0x0244F2U: f_0244F2(); return true;
    case 0x024520U: f_024520(); return true;
    case 0x024586U: f_024586(); return true;
    case 0x0245ACU: f_0245AC(); return true;
    case 0x0245CEU: f_0245CE(); return true;
    case 0x02461EU: f_02461E(); return true;
    case 0x0264A4U: f_0264A4(); return true;
    case 0x0264B8U: f_0264B8(); return true;
    case 0x0264CCU: f_0264CC(); return true;
    case 0x0265A4U: f_0265A4(); return true;
    case 0x0265CAU: f_0265CA(); return true;
    case 0x02662EU: f_02662E(); return true;
    case 0x026690U: f_026690(); return true;
    case 0x0266B2U: f_0266B2(); return true;
    case 0x026706U: f_026706(); return true;
    case 0x026754U: f_026754(); return true;
    case 0x026782U: f_026782(); return true;
    case 0x0267EAU: f_0267EA(); return true;
    case 0x026816U: f_026816(); return true;
    case 0x02681CU: f_02681C(); return true;
    case 0x026878U: f_026878(); return true;
    case 0x0268C2U: f_0268C2(); return true;
    case 0x0268E4U: f_0268E4(); return true;
    case 0x0268FEU: f_0268FE(); return true;
    case 0x026914U: f_026914(); return true;
    case 0x026968U: f_026968(); return true;
    case 0x0269F4U: f_0269F4(); return true;
    case 0x026A12U: f_026A12(); return true;
    case 0x026A3EU: f_026A3E(); return true;
    case 0x026A6AU: f_026A6A(); return true;
    case 0x026AB6U: f_026AB6(); return true;
    case 0x026AEAU: f_026AEA(); return true;
    case 0x026B04U: f_026B04(); return true;
    case 0x026B2CU: f_026B2C(); return true;
    case 0x026B62U: f_026B62(); return true;
    case 0x026BD8U: f_026BD8(); return true;
    case 0x026BE0U: f_026BE0(); return true;
    case 0x026BE8U: f_026BE8(); return true;
    case 0x026C52U: f_026C52(); return true;
    case 0x026C9CU: f_026C9C(); return true;
    case 0x026CD2U: f_026CD2(); return true;
    case 0x026CEAU: f_026CEA(); return true;
    case 0x026D76U: f_026D76(); return true;
    case 0x026D8EU: f_026D8E(); return true;
    case 0x026DAAU: f_026DAA(); return true;
    case 0x026DC2U: f_026DC2(); return true;
    case 0x026E20U: f_026E20(); return true;
    case 0x026E38U: f_026E38(); return true;
    case 0x026E96U: f_026E96(); return true;
    case 0x026F22U: f_026F22(); return true;
    case 0x026F78U: f_026F78(); return true;
    case 0x026FEAU: f_026FEA(); return true;
    case 0x02707CU: f_02707C(); return true;
    case 0x027098U: f_027098(); return true;
    case 0x0270ACU: f_0270AC(); return true;
    case 0x0270F4U: f_0270F4(); return true;
    case 0x02712EU: f_02712E(); return true;
    case 0x027166U: f_027166(); return true;
    case 0x027194U: f_027194(); return true;
    case 0x0271C8U: f_0271C8(); return true;
    case 0x0283A6U: f_0283A6(); return true;
    case 0x0283C0U: f_0283C0(); return true;
    case 0x0283DAU: f_0283DA(); return true;
    case 0x0283F4U: f_0283F4(); return true;
    case 0x02840EU: f_02840E(); return true;
    case 0x028428U: f_028428(); return true;
    case 0x02855EU: f_02855E(); return true;
    case 0x0285A2U: f_0285A2(); return true;
    case 0x0285C2U: f_0285C2(); return true;
    case 0x028682U: f_028682(); return true;
    case 0x0286D6U: f_0286D6(); return true;
    case 0x028720U: f_028720(); return true;
    case 0x028754U: f_028754(); return true;
    case 0x02875AU: f_02875A(); return true;
    case 0x02877AU: f_02877A(); return true;
    case 0x0287FEU: f_0287FE(); return true;
    case 0x02884EU: f_02884E(); return true;
    case 0x028870U: f_028870(); return true;
    case 0x0288CAU: f_0288CA(); return true;
    case 0x0288E6U: f_0288E6(); return true;
    case 0x0288F6U: f_0288F6(); return true;
    case 0x02898AU: f_02898A(); return true;
    case 0x0289D8U: f_0289D8(); return true;
    case 0x028A3CU: f_028A3C(); return true;
    case 0x028A54U: f_028A54(); return true;
    case 0x028A94U: f_028A94(); return true;
    case 0x028AD0U: f_028AD0(); return true;
    case 0x028B1EU: f_028B1E(); return true;
    case 0x028B58U: f_028B58(); return true;
    case 0x028BA0U: f_028BA0(); return true;
    case 0x028BFEU: f_028BFE(); return true;
    case 0x028C36U: f_028C36(); return true;
    case 0x028C66U: f_028C66(); return true;
    case 0x028D08U: f_028D08(); return true;
    case 0x028D10U: f_028D10(); return true;
    case 0x028D18U: f_028D18(); return true;
    case 0x028D56U: f_028D56(); return true;
    case 0x028E18U: f_028E18(); return true;
    case 0x028E24U: f_028E24(); return true;
    case 0x028E58U: f_028E58(); return true;
    case 0x028E6EU: f_028E6E(); return true;
    case 0x028EBAU: f_028EBA(); return true;
    case 0x028EE6U: f_028EE6(); return true;
    case 0x028EFCU: f_028EFC(); return true;
    case 0x028F1CU: f_028F1C(); return true;
    case 0x028F3EU: f_028F3E(); return true;
    case 0x028F6AU: f_028F6A(); return true;
    case 0x028FBEU: f_028FBE(); return true;
    case 0x028FDCU: f_028FDC(); return true;
    case 0x028FF0U: f_028FF0(); return true;
    case 0x029026U: f_029026(); return true;
    case 0x02903EU: f_02903E(); return true;
    case 0x029072U: f_029072(); return true;
    case 0x0290B2U: f_0290B2(); return true;
    case 0x0290C6U: f_0290C6(); return true;
    case 0x02913AU: f_02913A(); return true;
    case 0x029150U: f_029150(); return true;
    case 0x02919AU: f_02919A(); return true;
    case 0x02A9D2U: f_02A9D2(); return true;
    case 0x02A9E8U: f_02A9E8(); return true;
    case 0x02AAF6U: f_02AAF6(); return true;
    case 0x02AB88U: f_02AB88(); return true;
    case 0x02ABCAU: f_02ABCA(); return true;
    case 0x02AC3AU: f_02AC3A(); return true;
    case 0x02AC90U: f_02AC90(); return true;
    case 0x02ACFAU: f_02ACFA(); return true;
    case 0x02AD3CU: f_02AD3C(); return true;
    case 0x02ADBEU: f_02ADBE(); return true;
    case 0x02AE14U: f_02AE14(); return true;
    case 0x02AE24U: f_02AE24(); return true;
    case 0x02AEF4U: f_02AEF4(); return true;
    case 0x02AF20U: f_02AF20(); return true;
    case 0x02AFCEU: f_02AFCE(); return true;
    case 0x02B01EU: f_02B01E(); return true;
    case 0x02B0B8U: f_02B0B8(); return true;
    case 0x02B61AU: f_02B61A(); return true;
    case 0x02B624U: f_02B624(); return true;
    case 0x02B630U: f_02B630(); return true;
    case 0x02B6B8U: f_02B6B8(); return true;
    case 0x02B718U: f_02B718(); return true;
    case 0x02B746U: f_02B746(); return true;
    case 0x02B75CU: f_02B75C(); return true;
    case 0x02B774U: f_02B774(); return true;
    case 0x02B79AU: f_02B79A(); return true;
    case 0x02B7EAU: f_02B7EA(); return true;
    case 0x02B804U: f_02B804(); return true;
    case 0x02B814U: f_02B814(); return true;
    case 0x02B83AU: f_02B83A(); return true;
    case 0x02B8C4U: f_02B8C4(); return true;
    case 0x02B8F0U: f_02B8F0(); return true;
    case 0x02B92AU: f_02B92A(); return true;
    case 0x02B96AU: f_02B96A(); return true;
    case 0x02B97AU: f_02B97A(); return true;
    case 0x02BA34U: f_02BA34(); return true;
    case 0x02BA5AU: f_02BA5A(); return true;
    case 0x02BA8AU: f_02BA8A(); return true;
    case 0x02BADCU: f_02BADC(); return true;
    case 0x02BB36U: f_02BB36(); return true;
    case 0x02BB7AU: f_02BB7A(); return true;
    case 0x02BB94U: f_02BB94(); return true;
    case 0x02BBB6U: f_02BBB6(); return true;
    case 0x02BBECU: f_02BBEC(); return true;
    case 0x02BC04U: f_02BC04(); return true;
    case 0x02C4BAU: f_02C4BA(); return true;
    case 0x02C582U: f_02C582(); return true;
    case 0x02C5F6U: f_02C5F6(); return true;
    case 0x02C654U: f_02C654(); return true;
    case 0x02C6A4U: f_02C6A4(); return true;
    case 0x02C6D8U: f_02C6D8(); return true;
    case 0x02C7C0U: f_02C7C0(); return true;
    case 0x02C7CEU: f_02C7CE(); return true;
    case 0x02C7D6U: f_02C7D6(); return true;
    case 0x02C80EU: f_02C80E(); return true;
    case 0x02C836U: f_02C836(); return true;
    case 0x02C8BAU: f_02C8BA(); return true;
    case 0x02C908U: f_02C908(); return true;
    case 0x02C93AU: f_02C93A(); return true;
    case 0x02C964U: f_02C964(); return true;
    case 0x02C9D2U: f_02C9D2(); return true;
    case 0x02C9F4U: f_02C9F4(); return true;
    case 0x02CA14U: f_02CA14(); return true;
    case 0x02CA22U: f_02CA22(); return true;
    case 0x02CA34U: f_02CA34(); return true;
    case 0x02CA72U: f_02CA72(); return true;
    case 0x02CAE4U: f_02CAE4(); return true;
    case 0x02CB1EU: f_02CB1E(); return true;
    case 0x02CB54U: f_02CB54(); return true;
    case 0x02CB62U: f_02CB62(); return true;
    case 0x02CB8AU: f_02CB8A(); return true;
    case 0x02CB9EU: f_02CB9E(); return true;
    case 0x02CBB2U: f_02CBB2(); return true;
    case 0x02CBD6U: f_02CBD6(); return true;
    case 0x02CBDEU: f_02CBDE(); return true;
    case 0x02D650U: f_02D650(); return true;
    case 0x02D656U: f_02D656(); return true;
    case 0x02D69EU: f_02D69E(); return true;
    case 0x02D6A4U: f_02D6A4(); return true;
    case 0x02D6D8U: f_02D6D8(); return true;
    case 0x02D6DEU: f_02D6DE(); return true;
    case 0x02D6ECU: f_02D6EC(); return true;
    case 0x02D6F2U: f_02D6F2(); return true;
    case 0x02D7D8U: f_02D7D8(); return true;
    case 0x02D81AU: f_02D81A(); return true;
    case 0x02D86AU: f_02D86A(); return true;
    case 0x02D8F2U: f_02D8F2(); return true;
    case 0x02D924U: f_02D924(); return true;
    case 0x02D93EU: f_02D93E(); return true;
    case 0x02D992U: f_02D992(); return true;
    case 0x02D9B4U: f_02D9B4(); return true;
    case 0x02D9F8U: f_02D9F8(); return true;
    case 0x02DA1AU: f_02DA1A(); return true;
    case 0x02DA90U: f_02DA90(); return true;
    case 0x02DACCU: f_02DACC(); return true;
    case 0x02DAF8U: f_02DAF8(); return true;
    case 0x02DBACU: f_02DBAC(); return true;
    case 0x02DC16U: f_02DC16(); return true;
    case 0x02DC2CU: f_02DC2C(); return true;
    case 0x02DC48U: f_02DC48(); return true;
    case 0x02DCD6U: f_02DCD6(); return true;
    case 0x02DD42U: f_02DD42(); return true;
    case 0x02DD5AU: f_02DD5A(); return true;
    case 0x02DD68U: f_02DD68(); return true;
    case 0x02DD94U: f_02DD94(); return true;
    case 0x02DDBEU: f_02DDBE(); return true;
    case 0x02DDCAU: f_02DDCA(); return true;
    case 0x02DDD2U: f_02DDD2(); return true;
    case 0x02DDDAU: f_02DDDA(); return true;
    case 0x02DE00U: f_02DE00(); return true;
    case 0x02DEE8U: f_02DEE8(); return true;
    case 0x02DF14U: f_02DF14(); return true;
    case 0x02DF9CU: f_02DF9C(); return true;
    case 0x02DFC6U: f_02DFC6(); return true;
    case 0x02DFF0U: f_02DFF0(); return true;
    case 0x02E01CU: f_02E01C(); return true;
    case 0x02E056U: f_02E056(); return true;
    case 0x02E096U: f_02E096(); return true;
    case 0x02E0B6U: f_02E0B6(); return true;
    case 0x02E0E8U: f_02E0E8(); return true;
    case 0x02E124U: f_02E124(); return true;
    case 0x02E164U: f_02E164(); return true;
    case 0x02E192U: f_02E192(); return true;
    case 0x02E21AU: f_02E21A(); return true;
    case 0x02E254U: f_02E254(); return true;
    case 0x02E26EU: f_02E26E(); return true;
    case 0x02E29CU: f_02E29C(); return true;
    case 0x02E2E2U: f_02E2E2(); return true;
    case 0x02E2FEU: f_02E2FE(); return true;
    case 0x02E32AU: f_02E32A(); return true;
    case 0x02E348U: f_02E348(); return true;
    case 0x02E390U: f_02E390(); return true;
    case 0x02E398U: f_02E398(); return true;
    case 0x02E3B4U: f_02E3B4(); return true;
    case 0x02E44AU: f_02E44A(); return true;
    case 0x02E4ECU: f_02E4EC(); return true;
    case 0x02E4F8U: f_02E4F8(); return true;
    case 0x02E504U: f_02E504(); return true;
    case 0x02E510U: f_02E510(); return true;
    case 0x02E5B8U: f_02E5B8(); return true;
    case 0x02E654U: f_02E654(); return true;
    case 0x02E668U: f_02E668(); return true;
    case 0x02E67CU: f_02E67C(); return true;
    case 0x02E690U: f_02E690(); return true;
    case 0x02E6C0U: f_02E6C0(); return true;
    case 0x02E6D8U: f_02E6D8(); return true;
    case 0x02E704U: f_02E704(); return true;
    case 0x02E730U: f_02E730(); return true;
    case 0x02E7ACU: f_02E7AC(); return true;
    case 0x02E7D8U: f_02E7D8(); return true;
    case 0x02E7FAU: f_02E7FA(); return true;
    case 0x02E822U: f_02E822(); return true;
    case 0x02E840U: f_02E840(); return true;
    case 0x02E8B2U: f_02E8B2(); return true;
    case 0x02FD62U: f_02FD62(); return true;
    case 0x02FD70U: f_02FD70(); return true;
    case 0x02FDB2U: f_02FDB2(); return true;
    case 0x02FDC6U: f_02FDC6(); return true;
    case 0x02FDD4U: f_02FDD4(); return true;
    case 0x02FDE2U: f_02FDE2(); return true;
    case 0x02FDEAU: f_02FDEA(); return true;
    case 0x02FDF2U: f_02FDF2(); return true;
    case 0x02FE24U: f_02FE24(); return true;
    case 0x02FE58U: f_02FE58(); return true;
    case 0x02FEA4U: f_02FEA4(); return true;
    case 0x02FEE2U: f_02FEE2(); return true;
    case 0x02FF20U: f_02FF20(); return true;
    case 0x02FF3CU: f_02FF3C(); return true;
    case 0x02FF74U: f_02FF74(); return true;
    case 0x02FFA0U: f_02FFA0(); return true;
    case 0x02FFD4U: f_02FFD4(); return true;
    case 0x02FFF0U: f_02FFF0(); return true;
    case 0x030004U: f_030004(); return true;
    case 0x03005EU: f_03005E(); return true;
    case 0x0300CCU: f_0300CC(); return true;
    case 0x030122U: f_030122(); return true;
    case 0x030152U: f_030152(); return true;
    case 0x030176U: f_030176(); return true;
    case 0x030192U: f_030192(); return true;
    case 0x0301ECU: f_0301EC(); return true;
    case 0x03023CU: f_03023C(); return true;
    case 0x03027EU: f_03027E(); return true;
    case 0x0302AEU: f_0302AE(); return true;
    case 0x0302E2U: f_0302E2(); return true;
    case 0x030312U: f_030312(); return true;
    case 0x030334U: f_030334(); return true;
    case 0x03034CU: f_03034C(); return true;
    case 0x0303A6U: f_0303A6(); return true;
    case 0x0304D6U: f_0304D6(); return true;
    case 0x030508U: f_030508(); return true;
    case 0x030512U: f_030512(); return true;
    case 0x030540U: f_030540(); return true;
    case 0x0305A8U: f_0305A8(); return true;
    case 0x030600U: f_030600(); return true;
    case 0x030656U: f_030656(); return true;
    case 0x0306A2U: f_0306A2(); return true;
    case 0x0306C8U: f_0306C8(); return true;
    case 0x0306FEU: f_0306FE(); return true;
    case 0x030734U: f_030734(); return true;
    case 0x030756U: f_030756(); return true;
    case 0x030772U: f_030772(); return true;
    case 0x03078CU: f_03078C(); return true;
    case 0x0307E6U: f_0307E6(); return true;
    case 0x03082CU: f_03082C(); return true;
    case 0x030888U: f_030888(); return true;
    case 0x030926U: f_030926(); return true;
    case 0x030988U: f_030988(); return true;
    case 0x0309BEU: f_0309BE(); return true;
    case 0x030A22U: f_030A22(); return true;
    case 0x030A4CU: f_030A4C(); return true;
    case 0x030A88U: f_030A88(); return true;
    case 0x030B1EU: f_030B1E(); return true;
    case 0x030B5EU: f_030B5E(); return true;
    case 0x030BBCU: f_030BBC(); return true;
    case 0x030C5AU: f_030C5A(); return true;
    case 0x030CF8U: f_030CF8(); return true;
    case 0x030D40U: f_030D40(); return true;
    case 0x030DCAU: f_030DCA(); return true;
    case 0x030E30U: f_030E30(); return true;
    case 0x030E7CU: f_030E7C(); return true;
    case 0x030EEEU: f_030EEE(); return true;
    case 0x030F42U: f_030F42(); return true;
    case 0x030F4AU: f_030F4A(); return true;
    case 0x030F52U: f_030F52(); return true;
    case 0x030F5AU: f_030F5A(); return true;
    case 0x030F70U: f_030F70(); return true;
    case 0x030FB6U: f_030FB6(); return true;
    case 0x030FCEU: f_030FCE(); return true;
    case 0x031074U: f_031074(); return true;
    case 0x031100U: f_031100(); return true;
    case 0x031140U: f_031140(); return true;
    case 0x0335CEU: f_0335CE(); return true;
    case 0x0335DCU: f_0335DC(); return true;
    case 0x03368CU: f_03368C(); return true;
    case 0x0336F6U: f_0336F6(); return true;
    case 0x03376EU: f_03376E(); return true;
    case 0x033816U: f_033816(); return true;
    case 0x03392EU: f_03392E(); return true;
    case 0x0339D2U: f_0339D2(); return true;
    case 0x033A0EU: f_033A0E(); return true;
    case 0x033AAAU: f_033AAA(); return true;
    case 0x033AFAU: f_033AFA(); return true;
    case 0x033B66U: f_033B66(); return true;
    case 0x033B82U: f_033B82(); return true;
    case 0x033B92U: f_033B92(); return true;
    case 0x033C0CU: f_033C0C(); return true;
    case 0x033C58U: f_033C58(); return true;
    case 0x033CC6U: f_033CC6(); return true;
    case 0x033CE2U: f_033CE2(); return true;
    case 0x033D24U: f_033D24(); return true;
    case 0x033DBCU: f_033DBC(); return true;
    case 0x033E04U: f_033E04(); return true;
    case 0x033EA4U: f_033EA4(); return true;
    case 0x033F2AU: f_033F2A(); return true;
    case 0x033F6EU: f_033F6E(); return true;
    case 0x033F92U: f_033F92(); return true;
    case 0x033FAEU: f_033FAE(); return true;
    case 0x033FC4U: f_033FC4(); return true;
    case 0x033FCCU: f_033FCC(); return true;
    case 0x033FD4U: f_033FD4(); return true;
    case 0x033FDCU: f_033FDC(); return true;
    case 0x034058U: f_034058(); return true;
    case 0x034154U: f_034154(); return true;
    case 0x0341F6U: f_0341F6(); return true;
    case 0x03434CU: f_03434C(); return true;
    case 0x0343E6U: f_0343E6(); return true;
    case 0x03454EU: f_03454E(); return true;
    case 0x034678U: f_034678(); return true;
    case 0x034794U: f_034794(); return true;
    case 0x0347F8U: f_0347F8(); return true;
    case 0x034802U: f_034802(); return true;
    case 0x034818U: f_034818(); return true;
    case 0x03485EU: f_03485E(); return true;
    case 0x034876U: f_034876(); return true;
    case 0x034904U: f_034904(); return true;
    case 0x039FA2U: f_039FA2(); return true;
    case 0x039FB6U: f_039FB6(); return true;
    case 0x039FCAU: f_039FCA(); return true;
    case 0x039FDEU: f_039FDE(); return true;
    case 0x039FF2U: f_039FF2(); return true;
    case 0x03A006U: f_03A006(); return true;
    case 0x03A01AU: f_03A01A(); return true;
    case 0x03A02EU: f_03A02E(); return true;
    case 0x03A042U: f_03A042(); return true;
    case 0x03A0EAU: f_03A0EA(); return true;
    case 0x03A110U: f_03A110(); return true;
    case 0x03A122U: f_03A122(); return true;
    case 0x03A14AU: f_03A14A(); return true;
    case 0x03A242U: f_03A242(); return true;
    case 0x03A258U: f_03A258(); return true;
    case 0x03A276U: f_03A276(); return true;
    case 0x03A29CU: f_03A29C(); return true;
    case 0x03A2FEU: f_03A2FE(); return true;
    case 0x03A32CU: f_03A32C(); return true;
    case 0x03A3AAU: f_03A3AA(); return true;
    case 0x03A3DEU: f_03A3DE(); return true;
    case 0x03A44EU: f_03A44E(); return true;
    case 0x03A494U: f_03A494(); return true;
    case 0x03A504U: f_03A504(); return true;
    case 0x03A566U: f_03A566(); return true;
    case 0x03A594U: f_03A594(); return true;
    case 0x03A5D8U: f_03A5D8(); return true;
    case 0x03A600U: f_03A600(); return true;
    case 0x03A646U: f_03A646(); return true;
    case 0x03A66CU: f_03A66C(); return true;
    case 0x03A692U: f_03A692(); return true;
    case 0x03A6CAU: f_03A6CA(); return true;
    case 0x03A6FCU: f_03A6FC(); return true;
    case 0x03A722U: f_03A722(); return true;
    case 0x03A770U: f_03A770(); return true;
    case 0x03A796U: f_03A796(); return true;
    case 0x03A7BEU: f_03A7BE(); return true;
    case 0x03A7DCU: f_03A7DC(); return true;
    case 0x03A7F8U: f_03A7F8(); return true;
    case 0x03A81EU: f_03A81E(); return true;
    case 0x03A8E2U: f_03A8E2(); return true;
    case 0x03A908U: f_03A908(); return true;
    case 0x03A982U: f_03A982(); return true;
    case 0x03A9B8U: f_03A9B8(); return true;
    case 0x03A9D4U: f_03A9D4(); return true;
    case 0x03AA30U: f_03AA30(); return true;
    case 0x03AA7EU: f_03AA7E(); return true;
    case 0x03AAE0U: f_03AAE0(); return true;
    case 0x03AB1CU: f_03AB1C(); return true;
    case 0x03AB68U: f_03AB68(); return true;
    case 0x03ABACU: f_03ABAC(); return true;
    case 0x03ABD2U: f_03ABD2(); return true;
    case 0x03ABEAU: f_03ABEA(); return true;
    case 0x03AC18U: f_03AC18(); return true;
    case 0x03AC70U: f_03AC70(); return true;
    case 0x03AC8EU: f_03AC8E(); return true;
    case 0x03ACB4U: f_03ACB4(); return true;
    case 0x03ACC2U: f_03ACC2(); return true;
    case 0x03AD08U: f_03AD08(); return true;
    case 0x03AD30U: f_03AD30(); return true;
    case 0x03AD4EU: f_03AD4E(); return true;
    case 0x03AD6AU: f_03AD6A(); return true;
    case 0x03AD90U: f_03AD90(); return true;
    case 0x03ADBEU: f_03ADBE(); return true;
    case 0x03AE1EU: f_03AE1E(); return true;
    case 0x03AE56U: f_03AE56(); return true;
    case 0x03AE94U: f_03AE94(); return true;
    case 0x03AEBAU: f_03AEBA(); return true;
    case 0x03AEF2U: f_03AEF2(); return true;
    case 0x03AF0AU: f_03AF0A(); return true;
    case 0x03AF38U: f_03AF38(); return true;
    case 0x03AF90U: f_03AF90(); return true;
    case 0x03AFB6U: f_03AFB6(); return true;
    case 0x03AFFEU: f_03AFFE(); return true;
    case 0x03B024U: f_03B024(); return true;
    case 0x03B04AU: f_03B04A(); return true;
    case 0x03B082U: f_03B082(); return true;
    case 0x03B0B6U: f_03B0B6(); return true;
    case 0x03B0CCU: f_03B0CC(); return true;
    case 0x03B124U: f_03B124(); return true;
    case 0x03B14AU: f_03B14A(); return true;
    case 0x03B170U: f_03B170(); return true;
    case 0x03B196U: f_03B196(); return true;
    case 0x03B1C0U: f_03B1C0(); return true;
    case 0x03B1F2U: f_03B1F2(); return true;
    case 0x03B1F8U: f_03B1F8(); return true;
    case 0x03B206U: f_03B206(); return true;
    case 0x03B25CU: f_03B25C(); return true;
    case 0x03B284U: f_03B284(); return true;
    case 0x03B2A0U: f_03B2A0(); return true;
    case 0x03B2CCU: f_03B2CC(); return true;
    case 0x03B328U: f_03B328(); return true;
    case 0x03B38CU: f_03B38C(); return true;
    case 0x03B3A4U: f_03B3A4(); return true;
    case 0x03B3B2U: f_03B3B2(); return true;
    case 0x03B43AU: f_03B43A(); return true;
    case 0x03B466U: f_03B466(); return true;
    case 0x03B4A4U: f_03B4A4(); return true;
    case 0x03B4D4U: f_03B4D4(); return true;
    case 0x03B4F6U: f_03B4F6(); return true;
    case 0x03B528U: f_03B528(); return true;
    case 0x03B5A6U: f_03B5A6(); return true;
    case 0x03B5D0U: f_03B5D0(); return true;
    case 0x03B620U: f_03B620(); return true;
    case 0x03B64AU: f_03B64A(); return true;
    case 0x03B6C0U: f_03B6C0(); return true;
    case 0x03B6FEU: f_03B6FE(); return true;
    case 0x03B708U: f_03B708(); return true;
    case 0x03B710U: f_03B710(); return true;
    case 0x03B718U: f_03B718(); return true;
    case 0x03B730U: f_03B730(); return true;
    case 0x03B76CU: f_03B76C(); return true;
    case 0x03B7AAU: f_03B7AA(); return true;
    case 0x03B7D0U: f_03B7D0(); return true;
    case 0x03B7E6U: f_03B7E6(); return true;
    case 0x03B828U: f_03B828(); return true;
    case 0x03B852U: f_03B852(); return true;
    case 0x03B88AU: f_03B88A(); return true;
    case 0x03B89EU: f_03B89E(); return true;
    case 0x03B8C8U: f_03B8C8(); return true;
    case 0x03B944U: f_03B944(); return true;
    case 0x03B974U: f_03B974(); return true;
    case 0x03B9A0U: f_03B9A0(); return true;
    case 0x03B9C8U: f_03B9C8(); return true;
    case 0x03BA44U: f_03BA44(); return true;
    case 0x03D648U: f_03D648(); return true;
    case 0x03D656U: f_03D656(); return true;
    case 0x03D69EU: f_03D69E(); return true;
    case 0x03D6C4U: f_03D6C4(); return true;
    case 0x03D7B8U: f_03D7B8(); return true;
    case 0x03D7D6U: f_03D7D6(); return true;
    case 0x03D7FCU: f_03D7FC(); return true;
    case 0x03D82AU: f_03D82A(); return true;
    case 0x03D84EU: f_03D84E(); return true;
    case 0x03D86EU: f_03D86E(); return true;
    case 0x03D888U: f_03D888(); return true;
    case 0x03D904U: f_03D904(); return true;
    case 0x03D926U: f_03D926(); return true;
    case 0x03D964U: f_03D964(); return true;
    case 0x03D982U: f_03D982(); return true;
    case 0x03D9DEU: f_03D9DE(); return true;
    case 0x03DA16U: f_03DA16(); return true;
    case 0x03DA44U: f_03DA44(); return true;
    case 0x03DA70U: f_03DA70(); return true;
    case 0x03DABCU: f_03DABC(); return true;
    case 0x03DAE8U: f_03DAE8(); return true;
    case 0x03DB16U: f_03DB16(); return true;
    case 0x03DB3EU: f_03DB3E(); return true;
    case 0x03DB6CU: f_03DB6C(); return true;
    case 0x03DB8EU: f_03DB8E(); return true;
    case 0x03DBDEU: f_03DBDE(); return true;
    case 0x03DC0AU: f_03DC0A(); return true;
    case 0x03DC38U: f_03DC38(); return true;
    case 0x03DC58U: f_03DC58(); return true;
    case 0x03DC7AU: f_03DC7A(); return true;
    case 0x03DCCEU: f_03DCCE(); return true;
    case 0x03DD04U: f_03DD04(); return true;
    case 0x03DD20U: f_03DD20(); return true;
    case 0x03DD70U: f_03DD70(); return true;
    case 0x03DDB6U: f_03DDB6(); return true;
    case 0x03DDBAU: f_03DDBA(); return true;
    case 0x03DDF6U: f_03DDF6(); return true;
    case 0x03DE1CU: f_03DE1C(); return true;
    case 0x03DE3CU: f_03DE3C(); return true;
    case 0x03DE7CU: f_03DE7C(); return true;
    case 0x03DEAAU: f_03DEAA(); return true;
    case 0x03DF06U: f_03DF06(); return true;
    case 0x03DFBCU: f_03DFBC(); return true;
    case 0x03DFF0U: f_03DFF0(); return true;
    case 0x03E024U: f_03E024(); return true;
    case 0x03E06EU: f_03E06E(); return true;
    case 0x03E09CU: f_03E09C(); return true;
    case 0x03E0E6U: f_03E0E6(); return true;
    case 0x03E132U: f_03E132(); return true;
    case 0x03E17CU: f_03E17C(); return true;
    case 0x03E1AAU: f_03E1AA(); return true;
    case 0x03E1E2U: f_03E1E2(); return true;
    case 0x03E21CU: f_03E21C(); return true;
    case 0x03E24AU: f_03E24A(); return true;
    case 0x03E260U: f_03E260(); return true;
    case 0x03E288U: f_03E288(); return true;
    case 0x03E2AAU: f_03E2AA(); return true;
    case 0x03E2C2U: f_03E2C2(); return true;
    case 0x03E2DEU: f_03E2DE(); return true;
    case 0x03E386U: f_03E386(); return true;
    case 0x03E3C6U: f_03E3C6(); return true;
    case 0x03E3F4U: f_03E3F4(); return true;
    case 0x03E450U: f_03E450(); return true;
    case 0x03E514U: f_03E514(); return true;
    case 0x03E548U: f_03E548(); return true;
    case 0x03E57CU: f_03E57C(); return true;
    case 0x03E59CU: f_03E59C(); return true;
    case 0x03E5CAU: f_03E5CA(); return true;
    case 0x03E5E4U: f_03E5E4(); return true;
    case 0x03E63EU: f_03E63E(); return true;
    case 0x03E666U: f_03E666(); return true;
    case 0x03E68CU: f_03E68C(); return true;
    case 0x03E6B8U: f_03E6B8(); return true;
    case 0x03E6E6U: f_03E6E6(); return true;
    case 0x03E712U: f_03E712(); return true;
    case 0x03E75EU: f_03E75E(); return true;
    case 0x03E78AU: f_03E78A(); return true;
    case 0x03E7B8U: f_03E7B8(); return true;
    case 0x03E802U: f_03E802(); return true;
    case 0x03E830U: f_03E830(); return true;
    case 0x03E87AU: f_03E87A(); return true;
    case 0x03E8C6U: f_03E8C6(); return true;
    case 0x03E910U: f_03E910(); return true;
    case 0x03E93EU: f_03E93E(); return true;
    case 0x03E960U: f_03E960(); return true;
    case 0x03E98EU: f_03E98E(); return true;
    case 0x03E9B0U: f_03E9B0(); return true;
    case 0x03EA00U: f_03EA00(); return true;
    case 0x03EA2CU: f_03EA2C(); return true;
    case 0x03EA5AU: f_03EA5A(); return true;
    case 0x03EA7EU: f_03EA7E(); return true;
    case 0x03EAB2U: f_03EAB2(); return true;
    case 0x03EACCU: f_03EACC(); return true;
    case 0x03EAF0U: f_03EAF0(); return true;
    case 0x03EB62U: f_03EB62(); return true;
    case 0x03EB90U: f_03EB90(); return true;
    case 0x03EBAAU: f_03EBAA(); return true;
    case 0x03EBC6U: f_03EBC6(); return true;
    case 0x03EBF4U: f_03EBF4(); return true;
    case 0x03EBFCU: f_03EBFC(); return true;
    case 0x03EC04U: f_03EC04(); return true;
    case 0x03EC76U: f_03EC76(); return true;
    case 0x03ED52U: f_03ED52(); return true;
    case 0x03EDA4U: f_03EDA4(); return true;
    case 0x03EDCEU: f_03EDCE(); return true;
    case 0x03EDFCU: f_03EDFC(); return true;
    case 0x03EE12U: f_03EE12(); return true;
    case 0x03EE24U: f_03EE24(); return true;
    case 0x03EE48U: f_03EE48(); return true;
    case 0x03EEB0U: f_03EEB0(); return true;
    case 0x03EEDCU: f_03EEDC(); return true;
    case 0x03EF04U: f_03EF04(); return true;
    case 0x03EF18U: f_03EF18(); return true;
    case 0x03EFA4U: f_03EFA4(); return true;
    case 0x03F12AU: f_03F12A(); return true;
    case 0x03F16AU: f_03F16A(); return true;
    case 0x03F17EU: f_03F17E(); return true;
    case 0x03F192U: f_03F192(); return true;
    case 0x03F1C6U: f_03F1C6(); return true;
    case 0x040CE0U: f_040CE0(); return true;
    case 0x040CEEU: f_040CEE(); return true;
    case 0x040CFCU: f_040CFC(); return true;
    case 0x040D10U: f_040D10(); return true;
    case 0x040D22U: f_040D22(); return true;
    case 0x040DEEU: f_040DEE(); return true;
    case 0x040E4AU: f_040E4A(); return true;
    case 0x040EB8U: f_040EB8(); return true;
    case 0x040FAEU: f_040FAE(); return true;
    case 0x040FCEU: f_040FCE(); return true;
    case 0x041048U: f_041048(); return true;
    case 0x0410E6U: f_0410E6(); return true;
    case 0x04115AU: f_04115A(); return true;
    case 0x04119CU: f_04119C(); return true;
    case 0x04121AU: f_04121A(); return true;
    case 0x041258U: f_041258(); return true;
    case 0x0412E6U: f_0412E6(); return true;
    case 0x04130EU: f_04130E(); return true;
    case 0x04139AU: f_04139A(); return true;
    case 0x0413B6U: f_0413B6(); return true;
    case 0x0413F0U: f_0413F0(); return true;
    case 0x04140AU: f_04140A(); return true;
    case 0x04143AU: f_04143A(); return true;
    case 0x041462U: f_041462(); return true;
    case 0x04147EU: f_04147E(); return true;
    case 0x041498U: f_041498(); return true;
    case 0x0414CCU: f_0414CC(); return true;
    case 0x04151CU: f_04151C(); return true;
    case 0x04158CU: f_04158C(); return true;
    case 0x0415FEU: f_0415FE(); return true;
    case 0x041618U: f_041618(); return true;
    case 0x04162EU: f_04162E(); return true;
    case 0x041652U: f_041652(); return true;
    case 0x041668U: f_041668(); return true;
    case 0x0416BAU: f_0416BA(); return true;
    case 0x0416C4U: f_0416C4(); return true;
    case 0x0416E8U: f_0416E8(); return true;
    case 0x041702U: f_041702(); return true;
    case 0x041788U: f_041788(); return true;
    case 0x0417B6U: f_0417B6(); return true;
    case 0x0417CCU: f_0417CC(); return true;
    case 0x041836U: f_041836(); return true;
    case 0x041852U: f_041852(); return true;
    case 0x041872U: f_041872(); return true;
    case 0x04188CU: f_04188C(); return true;
    case 0x041914U: f_041914(); return true;
    case 0x0419E2U: f_0419E2(); return true;
    case 0x041A5AU: f_041A5A(); return true;
    case 0x041A74U: f_041A74(); return true;
    case 0x041B8CU: f_041B8C(); return true;
    case 0x041CACU: f_041CAC(); return true;
    case 0x041D12U: f_041D12(); return true;
    case 0x041D2CU: f_041D2C(); return true;
    case 0x041D70U: f_041D70(); return true;
    case 0x041D8AU: f_041D8A(); return true;
    case 0x041E22U: f_041E22(); return true;
    case 0x041E4AU: f_041E4A(); return true;
    case 0x041EACU: f_041EAC(); return true;
    case 0x041ED4U: f_041ED4(); return true;
    case 0x041F08U: f_041F08(); return true;
    case 0x041F22U: f_041F22(); return true;
    case 0x041F48U: f_041F48(); return true;
    case 0x041F62U: f_041F62(); return true;
    case 0x041FA0U: f_041FA0(); return true;
    case 0x041FCAU: f_041FCA(); return true;
    case 0x041FE8U: f_041FE8(); return true;
    case 0x041FFEU: f_041FFE(); return true;
    case 0x042016U: f_042016(); return true;
    case 0x04202CU: f_04202C(); return true;
    case 0x042044U: f_042044(); return true;
    case 0x04207CU: f_04207C(); return true;
    case 0x04209EU: f_04209E(); return true;
    case 0x0420A6U: f_0420A6(); return true;
    case 0x0420AEU: f_0420AE(); return true;
    case 0x042158U: f_042158(); return true;
    case 0x0421D2U: f_0421D2(); return true;
    case 0x0421FCU: f_0421FC(); return true;
    case 0x042216U: f_042216(); return true;
    case 0x04226EU: f_04226E(); return true;
    case 0x0436D0U: f_0436D0(); return true;
    case 0x0436D8U: f_0436D8(); return true;
    case 0x0436E6U: f_0436E6(); return true;
    case 0x043826U: f_043826(); return true;
    case 0x043882U: f_043882(); return true;
    case 0x0438A6U: f_0438A6(); return true;
    case 0x043914U: f_043914(); return true;
    case 0x04394CU: f_04394C(); return true;
    case 0x043966U: f_043966(); return true;
    case 0x0439BCU: f_0439BC(); return true;
    case 0x043A58U: f_043A58(); return true;
    case 0x043A7CU: f_043A7C(); return true;
    case 0x043A9CU: f_043A9C(); return true;
    case 0x043AD8U: f_043AD8(); return true;
    case 0x043B52U: f_043B52(); return true;
    case 0x043B84U: f_043B84(); return true;
    case 0x043BC4U: f_043BC4(); return true;
    case 0x043C22U: f_043C22(); return true;
    case 0x043C42U: f_043C42(); return true;
    case 0x043C52U: f_043C52(); return true;
    case 0x043C7CU: f_043C7C(); return true;
    case 0x043C96U: f_043C96(); return true;
    case 0x043DFEU: f_043DFE(); return true;
    case 0x043E30U: f_043E30(); return true;
    case 0x043E4EU: f_043E4E(); return true;
    case 0x043E7CU: f_043E7C(); return true;
    case 0x043E96U: f_043E96(); return true;
    case 0x043EC8U: f_043EC8(); return true;
    case 0x043EE2U: f_043EE2(); return true;
    case 0x043F16U: f_043F16(); return true;
    case 0x043F52U: f_043F52(); return true;
    case 0x043F96U: f_043F96(); return true;
    case 0x043FB0U: f_043FB0(); return true;
    case 0x043FD8U: f_043FD8(); return true;
    case 0x04405AU: f_04405A(); return true;
    case 0x044114U: f_044114(); return true;
    case 0x044146U: f_044146(); return true;
    case 0x04415EU: f_04415E(); return true;
    case 0x044168U: f_044168(); return true;
    case 0x0441C2U: f_0441C2(); return true;
    case 0x0441DCU: f_0441DC(); return true;
    case 0x0441E4U: f_0441E4(); return true;
    case 0x0441ECU: f_0441EC(); return true;
    case 0x0441F4U: f_0441F4(); return true;
    case 0x0442A6U: f_0442A6(); return true;
    case 0x04431EU: f_04431E(); return true;
    case 0x044344U: f_044344(); return true;
    case 0x0443C6U: f_0443C6(); return true;
    case 0x0443E0U: f_0443E0(); return true;
    case 0x0443FAU: f_0443FA(); return true;
    case 0x044438U: f_044438(); return true;
    case 0x044452U: f_044452(); return true;
    case 0x044482U: f_044482(); return true;
    case 0x04449CU: f_04449C(); return true;
    case 0x044526U: f_044526(); return true;
    case 0x044564U: f_044564(); return true;
    case 0x044598U: f_044598(); return true;
    case 0x045728U: f_045728(); return true;
    case 0x045770U: f_045770(); return true;
    case 0x0457D6U: f_0457D6(); return true;
    case 0x0457ECU: f_0457EC(); return true;
    case 0x045804U: f_045804(); return true;
    case 0x04581CU: f_04581C(); return true;
    case 0x045852U: f_045852(); return true;
    case 0x045882U: f_045882(); return true;
    case 0x0458B8U: f_0458B8(); return true;
    case 0x0458D4U: f_0458D4(); return true;
    case 0x045906U: f_045906(); return true;
    case 0x045998U: f_045998(); return true;
    case 0x0459CEU: f_0459CE(); return true;
    case 0x0459F6U: f_0459F6(); return true;
    case 0x045A34U: f_045A34(); return true;
    case 0x045A40U: f_045A40(); return true;
    case 0x045A6EU: f_045A6E(); return true;
    case 0x045A8EU: f_045A8E(); return true;
    case 0x045B06U: f_045B06(); return true;
    case 0x045B24U: f_045B24(); return true;
    case 0x045B72U: f_045B72(); return true;
    case 0x045B8EU: f_045B8E(); return true;
    case 0x045BECU: f_045BEC(); return true;
    case 0x045C08U: f_045C08(); return true;
    case 0x045C18U: f_045C18(); return true;
    case 0x045C50U: f_045C50(); return true;
    case 0x045C92U: f_045C92(); return true;
    case 0x045CB2U: f_045CB2(); return true;
    case 0x045CE2U: f_045CE2(); return true;
    case 0x045CECU: f_045CEC(); return true;
    case 0x045D1EU: f_045D1E(); return true;
    case 0x045D38U: f_045D38(); return true;
    case 0x045D9AU: f_045D9A(); return true;
    case 0x045DA8U: f_045DA8(); return true;
    case 0x045DB0U: f_045DB0(); return true;
    case 0x045E5CU: f_045E5C(); return true;
    case 0x045ED8U: f_045ED8(); return true;
    case 0x045F40U: f_045F40(); return true;
    case 0x045FDAU: f_045FDA(); return true;
    case 0x046036U: f_046036(); return true;
    case 0x046080U: f_046080(); return true;
    case 0x046084U: f_046084(); return true;
    case 0x0460EAU: f_0460EA(); return true;
    case 0x046124U: f_046124(); return true;
    case 0x047480U: f_047480(); return true;
    case 0x0474A2U: f_0474A2(); return true;
    case 0x0474AAU: f_0474AA(); return true;
    case 0x0474CAU: f_0474CA(); return true;
    case 0x0474EAU: f_0474EA(); return true;
    case 0x04750CU: f_04750C(); return true;
    case 0x04752EU: f_04752E(); return true;
    case 0x047550U: f_047550(); return true;
    case 0x047572U: f_047572(); return true;
    case 0x047584U: f_047584(); return true;
    case 0x047596U: f_047596(); return true;
    case 0x0475D6U: f_0475D6(); return true;
    case 0x04766CU: f_04766C(); return true;
    case 0x047680U: f_047680(); return true;
    case 0x0476E2U: f_0476E2(); return true;
    case 0x04775EU: f_04775E(); return true;
    case 0x047780U: f_047780(); return true;
    case 0x0477ECU: f_0477EC(); return true;
    case 0x04781AU: f_04781A(); return true;
    case 0x047848U: f_047848(); return true;
    case 0x0478B6U: f_0478B6(); return true;
    case 0x0478CCU: f_0478CC(); return true;
    case 0x0478E4U: f_0478E4(); return true;
    case 0x0478FEU: f_0478FE(); return true;
    case 0x04791EU: f_04791E(); return true;
    case 0x047956U: f_047956(); return true;
    case 0x047C36U: f_047C36(); return true;
    case 0x047CA6U: f_047CA6(); return true;
    case 0x047CC0U: f_047CC0(); return true;
    case 0x047CE4U: f_047CE4(); return true;
    case 0x047D06U: f_047D06(); return true;
    case 0x047D2EU: f_047D2E(); return true;
    case 0x047D4AU: f_047D4A(); return true;
    case 0x047D6AU: f_047D6A(); return true;
    case 0x047D86U: f_047D86(); return true;
    case 0x047DA6U: f_047DA6(); return true;
    case 0x047DCCU: f_047DCC(); return true;
    case 0x047DECU: f_047DEC(); return true;
    case 0x047E02U: f_047E02(); return true;
    case 0x047E1CU: f_047E1C(); return true;
    case 0x047E46U: f_047E46(); return true;
    case 0x047E98U: f_047E98(); return true;
    case 0x048172U: f_048172(); return true;
    case 0x0481C4U: f_0481C4(); return true;
    case 0x04820AU: f_04820A(); return true;
    case 0x048220U: f_048220(); return true;
    case 0x048238U: f_048238(); return true;
    case 0x04824EU: f_04824E(); return true;
    case 0x04826AU: f_04826A(); return true;
    case 0x048280U: f_048280(); return true;
    case 0x0482B4U: f_0482B4(); return true;
    case 0x0484BCU: f_0484BC(); return true;
    case 0x0484CAU: f_0484CA(); return true;
    case 0x0484E6U: f_0484E6(); return true;
    case 0x048538U: f_048538(); return true;
    case 0x04856CU: f_04856C(); return true;
    case 0x048598U: f_048598(); return true;
    case 0x0485E2U: f_0485E2(); return true;
    case 0x048638U: f_048638(); return true;
    case 0x048652U: f_048652(); return true;
    case 0x048674U: f_048674(); return true;
    case 0x0486EAU: f_0486EA(); return true;
    case 0x048718U: f_048718(); return true;
    case 0x048730U: f_048730(); return true;
    case 0x048762U: f_048762(); return true;
    case 0x048786U: f_048786(); return true;
    case 0x048830U: f_048830(); return true;
    case 0x048838U: f_048838(); return true;
    case 0x0488C8U: f_0488C8(); return true;
    case 0x04894AU: f_04894A(); return true;
    case 0x048984U: f_048984(); return true;
    case 0x04900EU: f_04900E(); return true;
    case 0x049094U: f_049094(); return true;
    case 0x0490CEU: f_0490CE(); return true;
    case 0x049102U: f_049102(); return true;
    case 0x049158U: f_049158(); return true;
    case 0x04916EU: f_04916E(); return true;
    case 0x0491A2U: f_0491A2(); return true;
    case 0x0491BAU: f_0491BA(); return true;
    case 0x0491CEU: f_0491CE(); return true;
    case 0x04921CU: f_04921C(); return true;
    case 0x049236U: f_049236(); return true;
    case 0x049272U: f_049272(); return true;
    case 0x0492CEU: f_0492CE(); return true;
    case 0x0498F2U: f_0498F2(); return true;
    case 0x0498FAU: f_0498FA(); return true;
    case 0x049908U: f_049908(); return true;
    case 0x049910U: f_049910(); return true;
    case 0x049918U: f_049918(); return true;
    case 0x049936U: f_049936(); return true;
    case 0x049954U: f_049954(); return true;
    case 0x04996AU: f_04996A(); return true;
    case 0x0499E6U: f_0499E6(); return true;
    case 0x049A06U: f_049A06(); return true;
    case 0x049A1CU: f_049A1C(); return true;
    case 0x049A40U: f_049A40(); return true;
    case 0x049A56U: f_049A56(); return true;
    case 0x049A74U: f_049A74(); return true;
    case 0x049A90U: f_049A90(); return true;
    case 0x049ACCU: f_049ACC(); return true;
    case 0x049AF4U: f_049AF4(); return true;
    case 0x049B36U: f_049B36(); return true;
    case 0x049B62U: f_049B62(); return true;
    case 0x049BEAU: f_049BEA(); return true;
    case 0x049C10U: f_049C10(); return true;
    case 0x049C36U: f_049C36(); return true;
    case 0x049C50U: f_049C50(); return true;
    case 0x049C6EU: f_049C6E(); return true;
    case 0x049CECU: f_049CEC(); return true;
    case 0x049D20U: f_049D20(); return true;
    case 0x049D68U: f_049D68(); return true;
    case 0x049D80U: f_049D80(); return true;
    case 0x049DAEU: f_049DAE(); return true;
    case 0x049DB4U: f_049DB4(); return true;
    case 0x049DCEU: f_049DCE(); return true;
    case 0x049E0EU: f_049E0E(); return true;
    case 0x049E32U: f_049E32(); return true;
    case 0x049E50U: f_049E50(); return true;
    case 0x049E62U: f_049E62(); return true;
    case 0x049E82U: f_049E82(); return true;
    case 0x049E9EU: f_049E9E(); return true;
    case 0x049EC0U: f_049EC0(); return true;
    case 0x049EDEU: f_049EDE(); return true;
    case 0x049F24U: f_049F24(); return true;
    case 0x049F40U: f_049F40(); return true;
    case 0x049F5AU: f_049F5A(); return true;
    case 0x049F8EU: f_049F8E(); return true;
    case 0x049FBEU: f_049FBE(); return true;
    case 0x049FE6U: f_049FE6(); return true;
    case 0x04A002U: f_04A002(); return true;
    case 0x04A020U: f_04A020(); return true;
    case 0x04A03EU: f_04A03E(); return true;
    case 0x04A07AU: f_04A07A(); return true;
    case 0x04A096U: f_04A096(); return true;
    case 0x04A0DAU: f_04A0DA(); return true;
    case 0x04A0E2U: f_04A0E2(); return true;
    case 0x04A0ECU: f_04A0EC(); return true;
    case 0x04A0F6U: f_04A0F6(); return true;
    case 0x04A140U: f_04A140(); return true;
    case 0x04A176U: f_04A176(); return true;
    case 0x04A1C0U: f_04A1C0(); return true;
    case 0x04A208U: f_04A208(); return true;
    case 0x04A214U: f_04A214(); return true;
    case 0x04A2ECU: f_04A2EC(); return true;
    case 0x04A31CU: f_04A31C(); return true;
    case 0x04A334U: f_04A334(); return true;
    case 0x04A36AU: f_04A36A(); return true;
    case 0x04A3B8U: f_04A3B8(); return true;
    case 0x04A3F6U: f_04A3F6(); return true;
    case 0x04D22EU: f_04D22E(); return true;
    case 0x04D250U: f_04D250(); return true;
    case 0x04D266U: f_04D266(); return true;
    case 0x04D29CU: f_04D29C(); return true;
    case 0x04D334U: f_04D334(); return true;
    case 0x04D488U: f_04D488(); return true;
    case 0x04D4CCU: f_04D4CC(); return true;
    case 0x04D4E4U: f_04D4E4(); return true;
    case 0x04D570U: f_04D570(); return true;
    case 0x04D686U: f_04D686(); return true;
    case 0x04D6AAU: f_04D6AA(); return true;
    case 0x04D6C2U: f_04D6C2(); return true;
    case 0x04D76CU: f_04D76C(); return true;
    case 0x04D8E4U: f_04D8E4(); return true;
    case 0x04D962U: f_04D962(); return true;
    case 0x04D9AEU: f_04D9AE(); return true;
    case 0x04D9BCU: f_04D9BC(); return true;
    case 0x04DE32U: f_04DE32(); return true;
    case 0x04DED4U: f_04DED4(); return true;
    case 0x04DF6EU: f_04DF6E(); return true;
    case 0x04DF88U: f_04DF88(); return true;
    case 0x04E016U: f_04E016(); return true;
    case 0x04E04EU: f_04E04E(); return true;
    case 0x04E11CU: f_04E11C(); return true;
    case 0x052744U: f_052744(); return true;
    case 0x052768U: f_052768(); return true;
    case 0x052850U: f_052850(); return true;
    case 0x0528E2U: f_0528E2(); return true;
    case 0x052904U: f_052904(); return true;
    case 0x052906U: f_052906(); return true;
    case 0x052B1CU: f_052B1C(); return true;
    case 0x052BB6U: f_052BB6(); return true;
    case 0x052BDEU: f_052BDE(); return true;
    case 0x052C36U: f_052C36(); return true;
    case 0x052C9AU: f_052C9A(); return true;
    case 0x052D68U: f_052D68(); return true;
    case 0x052D74U: f_052D74(); return true;
    case 0x052D8CU: f_052D8C(); return true;
    case 0x052DA4U: f_052DA4(); return true;
    case 0x052E52U: f_052E52(); return true;
    case 0x052E7CU: f_052E7C(); return true;
    case 0x052E98U: f_052E98(); return true;
    case 0x052F0AU: f_052F0A(); return true;
    case 0x052F26U: f_052F26(); return true;
    case 0x052F2CU: f_052F2C(); return true;
    case 0x052F44U: f_052F44(); return true;
    case 0x05368AU: f_05368A(); return true;
    case 0x053692U: f_053692(); return true;
    case 0x053BDAU: f_053BDA(); return true;
    case 0x053BE8U: f_053BE8(); return true;
    case 0x053C18U: f_053C18(); return true;
    case 0x053C40U: f_053C40(); return true;
    case 0x053C5CU: f_053C5C(); return true;
    case 0x053C78U: f_053C78(); return true;
    case 0x053CC0U: f_053CC0(); return true;
    case 0x053CEAU: f_053CEA(); return true;
    case 0x053CF0U: f_053CF0(); return true;
    case 0x053D10U: f_053D10(); return true;
    case 0x053D5AU: f_053D5A(); return true;
    case 0x053DEAU: f_053DEA(); return true;
    case 0x053E1EU: f_053E1E(); return true;
    case 0x053E26U: f_053E26(); return true;
    case 0x053EC6U: f_053EC6(); return true;
    case 0x053FB2U: f_053FB2(); return true;
    case 0x053FECU: f_053FEC(); return true;
    case 0x053FFEU: f_053FFE(); return true;
    case 0x054026U: f_054026(); return true;
    case 0x05405CU: f_05405C(); return true;
    case 0x0540C4U: f_0540C4(); return true;
    case 0x0540EAU: f_0540EA(); return true;
    case 0x054528U: f_054528(); return true;
    case 0x054850U: f_054850(); return true;
    case 0x054896U: f_054896(); return true;
    case 0x0548E2U: f_0548E2(); return true;
    case 0x054924U: f_054924(); return true;
    case 0x054D28U: f_054D28(); return true;
    case 0x054D4EU: f_054D4E(); return true;
    case 0x054D94U: f_054D94(); return true;
    case 0x054DB6U: f_054DB6(); return true;
    case 0x054E00U: f_054E00(); return true;
    case 0x054E20U: f_054E20(); return true;
    case 0x054E56U: f_054E56(); return true;
    case 0x054E76U: f_054E76(); return true;
    case 0x054EA2U: f_054EA2(); return true;
    case 0x0551FEU: f_0551FE(); return true;
    case 0x055236U: f_055236(); return true;
    case 0x055ED8U: f_055ED8(); return true;
    case 0x055EE4U: f_055EE4(); return true;
    case 0x055F20U: f_055F20(); return true;
    case 0x055F72U: f_055F72(); return true;
    case 0x055F92U: f_055F92(); return true;
    case 0x055FC2U: f_055FC2(); return true;
    case 0x055FD4U: f_055FD4(); return true;
    case 0x05602EU: f_05602E(); return true;
    case 0x05612AU: f_05612A(); return true;
    case 0x0561B0U: f_0561B0(); return true;
    case 0x0561C2U: f_0561C2(); return true;
    case 0x05620CU: f_05620C(); return true;
    case 0x056254U: f_056254(); return true;
    case 0x056290U: f_056290(); return true;
    case 0x0562A8U: f_0562A8(); return true;
    case 0x0562EEU: f_0562EE(); return true;
    case 0x056314U: f_056314(); return true;
    case 0x056358U: f_056358(); return true;
    case 0x0563CCU: f_0563CC(); return true;
    case 0x056468U: f_056468(); return true;
    case 0x0564EEU: f_0564EE(); return true;
    case 0x05657AU: f_05657A(); return true;
    case 0x0565B4U: f_0565B4(); return true;
    case 0x056C00U: f_056C00(); return true;
    case 0x056D78U: f_056D78(); return true;
    case 0x056D98U: f_056D98(); return true;
    case 0x056DB8U: f_056DB8(); return true;
    case 0x056DD8U: f_056DD8(); return true;
    case 0x056E18U: f_056E18(); return true;
    case 0x057192U: f_057192(); return true;
    case 0x0571BCU: f_0571BC(); return true;
    case 0x057212U: f_057212(); return true;
    case 0x0572BEU: f_0572BE(); return true;
    case 0x0572D2U: f_0572D2(); return true;
    case 0x057400U: f_057400(); return true;
    case 0x05742EU: f_05742E(); return true;
    case 0x05745CU: f_05745C(); return true;
    case 0x057490U: f_057490(); return true;
    case 0x0574BEU: f_0574BE(); return true;
    case 0x057504U: f_057504(); return true;
    case 0x057610U: f_057610(); return true;
    case 0x05764AU: f_05764A(); return true;
    case 0x057686U: f_057686(); return true;
    case 0x0576A4U: f_0576A4(); return true;
    case 0x0576D6U: f_0576D6(); return true;
    case 0x05779CU: f_05779C(); return true;
    case 0x0578EAU: f_0578EA(); return true;
    case 0x0578FEU: f_0578FE(); return true;
    case 0x057912U: f_057912(); return true;
    case 0x057960U: f_057960(); return true;
    case 0x0579BCU: f_0579BC(); return true;
    case 0x0579CEU: f_0579CE(); return true;
    case 0x0579E0U: f_0579E0(); return true;
    case 0x057A26U: f_057A26(); return true;
    case 0x057B7CU: f_057B7C(); return true;
    case 0x057BE6U: f_057BE6(); return true;
    case 0x057C0CU: f_057C0C(); return true;
    case 0x058160U: f_058160(); return true;
    case 0x0581B0U: f_0581B0(); return true;
    case 0x058200U: f_058200(); return true;
    case 0x05828AU: f_05828A(); return true;
    case 0x0582F4U: f_0582F4(); return true;
    case 0x05837EU: f_05837E(); return true;
    case 0x058408U: f_058408(); return true;
    case 0x05845AU: f_05845A(); return true;
    case 0x058702U: f_058702(); return true;
    case 0x058734U: f_058734(); return true;
    case 0x058788U: f_058788(); return true;
    case 0x05879CU: f_05879C(); return true;
    case 0x0587CAU: f_0587CA(); return true;
    case 0x0587F2U: f_0587F2(); return true;
    case 0x058818U: f_058818(); return true;
    case 0x0588BEU: f_0588BE(); return true;
    case 0x0588F8U: f_0588F8(); return true;
    case 0x058910U: f_058910(); return true;
    case 0x058930U: f_058930(); return true;
    case 0x058952U: f_058952(); return true;
    case 0x05897CU: f_05897C(); return true;
    case 0x058996U: f_058996(); return true;
    case 0x0589B8U: f_0589B8(); return true;
    case 0x0589F8U: f_0589F8(); return true;
    case 0x058A2EU: f_058A2E(); return true;
    case 0x058A4EU: f_058A4E(); return true;
    case 0x058A68U: f_058A68(); return true;
    case 0x058A90U: f_058A90(); return true;
    case 0x058AC0U: f_058AC0(); return true;
    case 0x058B4CU: f_058B4C(); return true;
    case 0x058B58U: f_058B58(); return true;
    case 0x058BA0U: f_058BA0(); return true;
    case 0x058D00U: f_058D00(); return true;
    case 0x058D5AU: f_058D5A(); return true;
    case 0x058D96U: f_058D96(); return true;
    case 0x0595DCU: f_0595DC(); return true;
    case 0x0596B0U: f_0596B0(); return true;
    case 0x059844U: f_059844(); return true;
    case 0x0598F8U: f_0598F8(); return true;
    case 0x059910U: f_059910(); return true;
    case 0x05995AU: f_05995A(); return true;
    case 0x0599CAU: f_0599CA(); return true;
    case 0x0599E0U: f_0599E0(); return true;
    case 0x059A26U: f_059A26(); return true;
    case 0x059A3EU: f_059A3E(); return true;
    case 0x059A80U: f_059A80(); return true;
    case 0x059AEAU: f_059AEA(); return true;
    case 0x059CF2U: f_059CF2(); return true;
    case 0x059D80U: f_059D80(); return true;
    case 0x059E1AU: f_059E1A(); return true;
    case 0x059ECCU: f_059ECC(); return true;
    case 0x059F44U: f_059F44(); return true;
    case 0x059F54U: f_059F54(); return true;
    case 0x059FCEU: f_059FCE(); return true;
    case 0x059FDCU: f_059FDC(); return true;
    case 0x05A00AU: f_05A00A(); return true;
    case 0x05A03CU: f_05A03C(); return true;
    case 0x05A062U: f_05A062(); return true;
    case 0x05A2A2U: f_05A2A2(); return true;
    case 0x05A2B4U: f_05A2B4(); return true;
    case 0x05A2C6U: f_05A2C6(); return true;
    case 0x05A346U: f_05A346(); return true;
    case 0x05B22AU: f_05B22A(); return true;
    case 0x05B284U: f_05B284(); return true;
    case 0x05B2DAU: f_05B2DA(); return true;
    case 0x05B31EU: f_05B31E(); return true;
    case 0x05B340U: f_05B340(); return true;
    case 0x05B394U: f_05B394(); return true;
    case 0x05B3B8U: f_05B3B8(); return true;
    case 0x05BC3EU: f_05BC3E(); return true;
    case 0x05BC94U: f_05BC94(); return true;
    case 0x05BCF2U: f_05BCF2(); return true;
    case 0x05BD14U: f_05BD14(); return true;
    case 0x05BD5CU: f_05BD5C(); return true;
    case 0x05BDD4U: f_05BDD4(); return true;
    case 0x05BDE8U: f_05BDE8(); return true;
    case 0x05BDFCU: f_05BDFC(); return true;
    case 0x05BE52U: f_05BE52(); return true;
    case 0x05BE74U: f_05BE74(); return true;
    case 0x05BEFEU: f_05BEFE(); return true;
    case 0x05BF3AU: f_05BF3A(); return true;
    case 0x05BF8CU: f_05BF8C(); return true;
    case 0x05C0F6U: f_05C0F6(); return true;
    case 0x05C14AU: f_05C14A(); return true;
    case 0x05C186U: f_05C186(); return true;
    case 0x05C1D2U: f_05C1D2(); return true;
    case 0x05C1E8U: f_05C1E8(); return true;
    case 0x05C21CU: f_05C21C(); return true;
    case 0x05DAFCU: f_05DAFC(); return true;
    case 0x05DB06U: f_05DB06(); return true;
    case 0x05DB10U: f_05DB10(); return true;
    case 0x05DB1AU: f_05DB1A(); return true;
    case 0x05DB9AU: f_05DB9A(); return true;
    case 0x05DC3EU: f_05DC3E(); return true;
    case 0x05DC6EU: f_05DC6E(); return true;
    case 0x05DC76U: f_05DC76(); return true;
    case 0x05DDB4U: f_05DDB4(); return true;
    case 0x05DDDCU: f_05DDDC(); return true;
    case 0x05DEE8U: f_05DEE8(); return true;
    case 0x05DF0CU: f_05DF0C(); return true;
    case 0x05DF30U: f_05DF30(); return true;
    case 0x05DF48U: f_05DF48(); return true;
    case 0x05E0BEU: f_05E0BE(); return true;
    case 0x05E0E2U: f_05E0E2(); return true;
    case 0x05E104U: f_05E104(); return true;
    case 0x05E14AU: f_05E14A(); return true;
    case 0x05E1F0U: f_05E1F0(); return true;
    case 0x05E208U: f_05E208(); return true;
    case 0x05E21AU: f_05E21A(); return true;
    case 0x05E224U: f_05E224(); return true;
    case 0x05E252U: f_05E252(); return true;
    case 0x05E270U: f_05E270(); return true;
    case 0x05E296U: f_05E296(); return true;
    case 0x05E6E6U: f_05E6E6(); return true;
    case 0x05E71AU: f_05E71A(); return true;
    case 0x05E7F4U: f_05E7F4(); return true;
    case 0x05E864U: f_05E864(); return true;
    case 0x05E8AAU: f_05E8AA(); return true;
    case 0x05E8B8U: f_05E8B8(); return true;
    case 0x05EA52U: f_05EA52(); return true;
    case 0x05EC1AU: f_05EC1A(); return true;
    case 0x05ECE2U: f_05ECE2(); return true;
    case 0x05ECF2U: f_05ECF2(); return true;
    case 0x05ED56U: f_05ED56(); return true;
    case 0x0647CEU: f_0647CE(); return true;
    case 0x064808U: f_064808(); return true;
    case 0x064854U: f_064854(); return true;
    case 0x064870U: f_064870(); return true;
    case 0x064A94U: f_064A94(); return true;
    case 0x064B00U: f_064B00(); return true;
    case 0x064B52U: f_064B52(); return true;
    case 0x064B78U: f_064B78(); return true;
    case 0x064D96U: f_064D96(); return true;
    case 0x064DDEU: f_064DDE(); return true;
    case 0x064DFCU: f_064DFC(); return true;
    case 0x064E3EU: f_064E3E(); return true;
    case 0x064EB8U: f_064EB8(); return true;
    case 0x064F48U: f_064F48(); return true;
    case 0x064F90U: f_064F90(); return true;
    case 0x064FCAU: f_064FCA(); return true;
    case 0x06503EU: f_06503E(); return true;
    case 0x0657C4U: f_0657C4(); return true;
    case 0x065864U: f_065864(); return true;
    case 0x0659A0U: f_0659A0(); return true;
    case 0x0659DAU: f_0659DA(); return true;
    case 0x0659F2U: f_0659F2(); return true;
    case 0x065A46U: f_065A46(); return true;
    case 0x0670FEU: f_0670FE(); return true;
    case 0x067108U: f_067108(); return true;
    case 0x067112U: f_067112(); return true;
    case 0x06711CU: f_06711C(); return true;
    case 0x06722CU: f_06722C(); return true;
    case 0x067266U: f_067266(); return true;
    case 0x06729CU: f_06729C(); return true;
    case 0x0672F0U: f_0672F0(); return true;
    case 0x067308U: f_067308(); return true;
    case 0x06743CU: f_06743C(); return true;
    case 0x06748AU: f_06748A(); return true;
    case 0x0675B2U: f_0675B2(); return true;
    case 0x0675F0U: f_0675F0(); return true;
    case 0x0676F8U: f_0676F8(); return true;
    case 0x06772EU: f_06772E(); return true;
    case 0x06781AU: f_06781A(); return true;
    case 0x067850U: f_067850(); return true;
    case 0x067984U: f_067984(); return true;
    case 0x067990U: f_067990(); return true;
    case 0x067A28U: f_067A28(); return true;
    case 0x067B14U: f_067B14(); return true;
    case 0x067B4EU: f_067B4E(); return true;
    case 0x067C68U: f_067C68(); return true;
    case 0x067C98U: f_067C98(); return true;
    case 0x067CE2U: f_067CE2(); return true;
    case 0x068096U: f_068096(); return true;
    case 0x06812EU: f_06812E(); return true;
    case 0x068578U: f_068578(); return true;
    case 0x0685C4U: f_0685C4(); return true;
    case 0x068724U: f_068724(); return true;
    case 0x06877CU: f_06877C(); return true;
    case 0x068E22U: f_068E22(); return true;
    case 0x068EDAU: f_068EDA(); return true;
    case 0x068F3EU: f_068F3E(); return true;
    case 0x068F94U: f_068F94(); return true;
    case 0x0690ACU: f_0690AC(); return true;
    case 0x069118U: f_069118(); return true;
    case 0x069170U: f_069170(); return true;
    case 0x06918AU: f_06918A(); return true;
    case 0x0691F0U: f_0691F0(); return true;
    case 0x069250U: f_069250(); return true;
    case 0x069274U: f_069274(); return true;
    case 0x0694EEU: f_0694EE(); return true;
    case 0x06957EU: f_06957E(); return true;
    case 0x0695B6U: f_0695B6(); return true;
    case 0x0695D4U: f_0695D4(); return true;
    case 0x06967EU: f_06967E(); return true;
    case 0x069692U: f_069692(); return true;
    case 0x0696A6U: f_0696A6(); return true;
    case 0x0696ECU: f_0696EC(); return true;
    case 0x06971CU: f_06971C(); return true;
    case 0x0697C2U: f_0697C2(); return true;
    case 0x0697F8U: f_0697F8(); return true;
    case 0x06982EU: f_06982E(); return true;
    case 0x06987CU: f_06987C(); return true;
    case 0x06989EU: f_06989E(); return true;
    case 0x06990CU: f_06990C(); return true;
    case 0x06ACFCU: f_06ACFC(); return true;
    case 0x06AD62U: f_06AD62(); return true;
    case 0x06ADA2U: f_06ADA2(); return true;
    case 0x06AE5AU: f_06AE5A(); return true;
    case 0x06AEA2U: f_06AEA2(); return true;
    case 0x06AEB2U: f_06AEB2(); return true;
    case 0x06AF3EU: f_06AF3E(); return true;
    case 0x06AF44U: f_06AF44(); return true;
    case 0x06AF54U: f_06AF54(); return true;
    case 0x06B00AU: f_06B00A(); return true;
    case 0x06B020U: f_06B020(); return true;
    case 0x06B090U: f_06B090(); return true;
    case 0x06B0A8U: f_06B0A8(); return true;
    case 0x06B176U: f_06B176(); return true;
    case 0x06B17EU: f_06B17E(); return true;
    case 0x06B190U: f_06B190(); return true;
    case 0x06B282U: f_06B282(); return true;
    case 0x06B2B2U: f_06B2B2(); return true;
    case 0x06B2E0U: f_06B2E0(); return true;
    case 0x06B358U: f_06B358(); return true;
    case 0x06B38EU: f_06B38E(); return true;
    case 0x06B420U: f_06B420(); return true;
    case 0x06B46CU: f_06B46C(); return true;
    case 0x06B594U: f_06B594(); return true;
    case 0x06B60EU: f_06B60E(); return true;
    case 0x06B64AU: f_06B64A(); return true;
    case 0x06B68CU: f_06B68C(); return true;
    case 0x06BA82U: f_06BA82(); return true;
    case 0x06BA96U: f_06BA96(); return true;
    case 0x06BAAAU: f_06BAAA(); return true;
    case 0x06BABEU: f_06BABE(); return true;
    case 0x06BB00U: f_06BB00(); return true;
    case 0x06BB42U: f_06BB42(); return true;
    case 0x06BB74U: f_06BB74(); return true;
    case 0x06BC30U: f_06BC30(); return true;
    case 0x06BC48U: f_06BC48(); return true;
    case 0x06BE2CU: f_06BE2C(); return true;
    case 0x06BE7CU: f_06BE7C(); return true;
    case 0x06BEE2U: f_06BEE2(); return true;
    case 0x06BF1CU: f_06BF1C(); return true;
    case 0x06BF2AU: f_06BF2A(); return true;
    case 0x06BF5AU: f_06BF5A(); return true;
    case 0x06BFBEU: f_06BFBE(); return true;
    case 0x06BFEEU: f_06BFEE(); return true;
    case 0x06C2AEU: f_06C2AE(); return true;
    case 0x06C302U: f_06C302(); return true;
    case 0x06C34CU: f_06C34C(); return true;
    case 0x06C41AU: f_06C41A(); return true;
    case 0x06C452U: f_06C452(); return true;
    case 0x06C46CU: f_06C46C(); return true;
    case 0x06C4DAU: f_06C4DA(); return true;
    case 0x06C4F4U: f_06C4F4(); return true;
    case 0x06CDE4U: f_06CDE4(); return true;
    case 0x06CDEEU: f_06CDEE(); return true;
    case 0x06CE36U: f_06CE36(); return true;
    case 0x06CE5CU: f_06CE5C(); return true;
    case 0x06CE6AU: f_06CE6A(); return true;
    case 0x06CE76U: f_06CE76(); return true;
    case 0x06CE92U: f_06CE92(); return true;
    case 0x06CEF8U: f_06CEF8(); return true;
    case 0x06CF06U: f_06CF06(); return true;
    case 0x06CF18U: f_06CF18(); return true;
    case 0x06CF76U: f_06CF76(); return true;
    case 0x06CFF2U: f_06CFF2(); return true;
    case 0x06D058U: f_06D058(); return true;
    case 0x06D09EU: f_06D09E(); return true;
    case 0x06D13CU: f_06D13C(); return true;
    case 0x06D1A8U: f_06D1A8(); return true;
    case 0x06D214U: f_06D214(); return true;
    case 0x06D27AU: f_06D27A(); return true;
    case 0x06D2F6U: f_06D2F6(); return true;
    case 0x06D358U: f_06D358(); return true;
    case 0x06D376U: f_06D376(); return true;
    case 0x06D87AU: f_06D87A(); return true;
    case 0x06D922U: f_06D922(); return true;
    case 0x06DA2EU: f_06DA2E(); return true;
    case 0x06DA76U: f_06DA76(); return true;
    case 0x06DA90U: f_06DA90(); return true;
    case 0x06DAC6U: f_06DAC6(); return true;
    case 0x06DB1EU: f_06DB1E(); return true;
    case 0x06DB48U: f_06DB48(); return true;
    case 0x06DE1EU: f_06DE1E(); return true;
    case 0x06DE38U: f_06DE38(); return true;
    case 0x06DE42U: f_06DE42(); return true;
    case 0x06DE8AU: f_06DE8A(); return true;
    case 0x06DEA0U: f_06DEA0(); return true;
    case 0x06DEDEU: f_06DEDE(); return true;
    case 0x06DF0EU: f_06DF0E(); return true;
    case 0x06DF5AU: f_06DF5A(); return true;
    case 0x06DF60U: f_06DF60(); return true;
    case 0x06DFA8U: f_06DFA8(); return true;
    case 0x06DFBEU: f_06DFBE(); return true;
    case 0x06DFFCU: f_06DFFC(); return true;
    case 0x06E024U: f_06E024(); return true;
    case 0x06E044U: f_06E044(); return true;
    case 0x06E056U: f_06E056(); return true;
    case 0x06E092U: f_06E092(); return true;
    case 0x06E0C2U: f_06E0C2(); return true;
    case 0x06E0DAU: f_06E0DA(); return true;
    case 0x06E13CU: f_06E13C(); return true;
    case 0x06E196U: f_06E196(); return true;
    case 0x06E1ACU: f_06E1AC(); return true;
    case 0x06E328U: f_06E328(); return true;
    case 0x06E37AU: f_06E37A(); return true;
    case 0x06E432U: f_06E432(); return true;
    case 0x06E4A2U: f_06E4A2(); return true;
    case 0x06E4B6U: f_06E4B6(); return true;
    case 0x06E4F2U: f_06E4F2(); return true;
    case 0x06E538U: f_06E538(); return true;
    case 0x06E55CU: f_06E55C(); return true;
    case 0x06E580U: f_06E580(); return true;
    case 0x06E5B8U: f_06E5B8(); return true;
    case 0x06EA72U: f_06EA72(); return true;
    case 0x06EAACU: f_06EAAC(); return true;
    case 0x06EC10U: f_06EC10(); return true;
    case 0x06EC74U: f_06EC74(); return true;
    case 0x06EEF2U: f_06EEF2(); return true;
    case 0x06EF7CU: f_06EF7C(); return true;
    case 0x06EFE4U: f_06EFE4(); return true;
    case 0x06F012U: f_06F012(); return true;
    case 0x06F05EU: f_06F05E(); return true;
    case 0x06F0C8U: f_06F0C8(); return true;
    case 0x06F1C2U: f_06F1C2(); return true;
    case 0x06F214U: f_06F214(); return true;
    case 0x06F23AU: f_06F23A(); return true;
    case 0x06F280U: f_06F280(); return true;
    case 0x06F2DAU: f_06F2DA(); return true;
    case 0x06F336U: f_06F336(); return true;
    case 0x06F35CU: f_06F35C(); return true;
    case 0x06F3B0U: f_06F3B0(); return true;
    case 0x06F40AU: f_06F40A(); return true;
    case 0x06F4E0U: f_06F4E0(); return true;
    case 0x06F4FCU: f_06F4FC(); return true;
    case 0x06F620U: f_06F620(); return true;
    case 0x06F630U: f_06F630(); return true;
    case 0x06F65CU: f_06F65C(); return true;
    case 0x06F6AAU: f_06F6AA(); return true;
    case 0x06F74EU: f_06F74E(); return true;
    case 0x06F77AU: f_06F77A(); return true;
    case 0x06F7E8U: f_06F7E8(); return true;
    case 0x06F850U: f_06F850(); return true;
    case 0x06F876U: f_06F876(); return true;
    case 0x06F950U: f_06F950(); return true;
    case 0x06F992U: f_06F992(); return true;
    case 0x06F9CAU: f_06F9CA(); return true;
    case 0x06FA08U: f_06FA08(); return true;
    case 0x06FA46U: f_06FA46(); return true;
    case 0x06FA70U: f_06FA70(); return true;
    case 0x06FA98U: f_06FA98(); return true;
    case 0x06FAC8U: f_06FAC8(); return true;
    case 0x06FB10U: f_06FB10(); return true;
    case 0x06FBB0U: f_06FBB0(); return true;
    case 0x06FBD8U: f_06FBD8(); return true;
    case 0x06FE12U: f_06FE12(); return true;
    case 0x06FE6AU: f_06FE6A(); return true;
    case 0x06FE94U: f_06FE94(); return true;
    case 0x06FEECU: f_06FEEC(); return true;
    case 0x06FF16U: f_06FF16(); return true;
    case 0x06FF1CU: f_06FF1C(); return true;
    case 0x06FF32U: f_06FF32(); return true;
    case 0x06FF62U: f_06FF62(); return true;
    case 0x06FF88U: f_06FF88(); return true;
    case 0x06FFF6U: f_06FFF6(); return true;
    case 0x07001CU: f_07001C(); return true;
    case 0x07009AU: f_07009A(); return true;
    case 0x07011AU: f_07011A(); return true;
    case 0x07013AU: f_07013A(); return true;
    case 0x070170U: f_070170(); return true;
    case 0x07017CU: f_07017C(); return true;
    case 0x0704CCU: f_0704CC(); return true;
    case 0x07053EU: f_07053E(); return true;
    case 0x07059EU: f_07059E(); return true;
    case 0x070602U: f_070602(); return true;
    case 0x07072AU: f_07072A(); return true;
    case 0x07079EU: f_07079E(); return true;
    case 0x0707D6U: f_0707D6(); return true;
    case 0x070848U: f_070848(); return true;
    case 0x0708BEU: f_0708BE(); return true;
    case 0x0708C6U: f_0708C6(); return true;
    case 0x070A66U: f_070A66(); return true;
    case 0x070A86U: f_070A86(); return true;
    case 0x070AA4U: f_070AA4(); return true;
    case 0x070AB8U: f_070AB8(); return true;
    case 0x070AE0U: f_070AE0(); return true;
    case 0x070B22U: f_070B22(); return true;
    case 0x070B8AU: f_070B8A(); return true;
    case 0x070C16U: f_070C16(); return true;
    case 0x070C4AU: f_070C4A(); return true;
    case 0x070C92U: f_070C92(); return true;
    case 0x070CC0U: f_070CC0(); return true;
    case 0x070CD6U: f_070CD6(); return true;
    case 0x070DE2U: f_070DE2(); return true;
    case 0x070DEAU: f_070DEA(); return true;
    case 0x070E3CU: f_070E3C(); return true;
    case 0x070E66U: f_070E66(); return true;
    case 0x070E7CU: f_070E7C(); return true;
    case 0x070E96U: f_070E96(); return true;
    case 0x070EBAU: f_070EBA(); return true;
    case 0x071172U: f_071172(); return true;
    case 0x07117EU: f_07117E(); return true;
    case 0x071198U: f_071198(); return true;
    case 0x0711A4U: f_0711A4(); return true;
    case 0x0711BEU: f_0711BE(); return true;
    case 0x0711E6U: f_0711E6(); return true;
    case 0x071212U: f_071212(); return true;
    case 0x071230U: f_071230(); return true;
    case 0x071256U: f_071256(); return true;
    case 0x071268U: f_071268(); return true;
    case 0x071310U: f_071310(); return true;
    case 0x071334U: f_071334(); return true;
    case 0x07136EU: f_07136E(); return true;
    case 0x071388U: f_071388(); return true;
    case 0x0713A4U: f_0713A4(); return true;
    case 0x0713CEU: f_0713CE(); return true;
    case 0x0713F8U: f_0713F8(); return true;
    case 0x0715B4U: f_0715B4(); return true;
    case 0x0716B2U: f_0716B2(); return true;
    case 0x0716E4U: f_0716E4(); return true;
    case 0x07172EU: f_07172E(); return true;
    case 0x071758U: f_071758(); return true;
    case 0x071DCAU: f_071DCA(); return true;
    case 0x071E0CU: f_071E0C(); return true;
    case 0x071F20U: f_071F20(); return true;
    case 0x071F56U: f_071F56(); return true;
    case 0x071F96U: f_071F96(); return true;
    case 0x071FD0U: f_071FD0(); return true;
    case 0x071FE0U: f_071FE0(); return true;
    case 0x072032U: f_072032(); return true;
    case 0x07203CU: f_07203C(); return true;
    case 0x072056U: f_072056(); return true;
    case 0x072070U: f_072070(); return true;
    case 0x072090U: f_072090(); return true;
    case 0x0720D6U: f_0720D6(); return true;
    case 0x07211CU: f_07211C(); return true;
    case 0x072128U: f_072128(); return true;
    case 0x072156U: f_072156(); return true;
    case 0x07217AU: f_07217A(); return true;
    case 0x072192U: f_072192(); return true;
    case 0x0721D2U: f_0721D2(); return true;
    case 0x0721F6U: f_0721F6(); return true;
    case 0x072200U: f_072200(); return true;
    case 0x07221AU: f_07221A(); return true;
    case 0x07222EU: f_07222E(); return true;
    case 0x07223AU: f_07223A(); return true;
    case 0x0722D2U: f_0722D2(); return true;
    case 0x072342U: f_072342(); return true;
    case 0x072350U: f_072350(); return true;
    case 0x07235EU: f_07235E(); return true;
    case 0x0723A2U: f_0723A2(); return true;
    case 0x0723C6U: f_0723C6(); return true;
    case 0x0723D0U: f_0723D0(); return true;
    case 0x072416U: f_072416(); return true;
    case 0x072452U: f_072452(); return true;
    case 0x07247AU: f_07247A(); return true;
    case 0x07285EU: f_07285E(); return true;
    case 0x072868U: f_072868(); return true;
    case 0x072880U: f_072880(); return true;
    case 0x0728B6U: f_0728B6(); return true;
    case 0x0728E4U: f_0728E4(); return true;
    case 0x07293EU: f_07293E(); return true;
    case 0x072988U: f_072988(); return true;
    case 0x072D8CU: f_072D8C(); return true;
    case 0x072D9AU: f_072D9A(); return true;
    case 0x072DA4U: f_072DA4(); return true;
    case 0x072DB2U: f_072DB2(); return true;
    case 0x072E86U: f_072E86(); return true;
    case 0x072E9CU: f_072E9C(); return true;
    case 0x0738F8U: f_0738F8(); return true;
    case 0x073972U: f_073972(); return true;
    case 0x073BFEU: f_073BFE(); return true;
    case 0x073C70U: f_073C70(); return true;
    case 0x073C94U: f_073C94(); return true;
    case 0x075E3AU: f_075E3A(); return true;
    case 0x075F4CU: f_075F4C(); return true;
    case 0x075FDCU: f_075FDC(); return true;
    case 0x075FF6U: f_075FF6(); return true;
    case 0x07603EU: f_07603E(); return true;
    case 0x0760A6U: f_0760A6(); return true;
    case 0x076110U: f_076110(); return true;
    case 0x076144U: f_076144(); return true;
    case 0x07618AU: f_07618A(); return true;
    case 0x0761A0U: f_0761A0(); return true;
    case 0x0761FCU: f_0761FC(); return true;
    case 0x0763B8U: f_0763B8(); return true;
    case 0x076462U: f_076462(); return true;
    case 0x07658AU: f_07658A(); return true;
    case 0x0765DAU: f_0765DA(); return true;
    case 0x076644U: f_076644(); return true;
    case 0x076704U: f_076704(); return true;
    case 0x07686EU: f_07686E(); return true;
    case 0x0768DEU: f_0768DE(); return true;
    case 0x0769D8U: f_0769D8(); return true;
    case 0x076E88U: f_076E88(kFromElsewhere, kFromElsewhere); return true;
    case 0x076EAEU: f_076EAE(kFromElsewhere, kFromElsewhere); return true;
    case 0x076FC2U: f_076FC2(kFromElsewhere, kFromElsewhere); return true;
    case 0x076FFCU: f_076FFC(kFromElsewhere, kFromElsewhere); return true;
    case 0x077042U: f_077042(kFromElsewhere, kFromElsewhere); return true;
    case 0x077080U: f_077080(); return true;
    case 0x0770E8U: f_0770E8(); return true;
    case 0x077140U: f_077140(); return true;
    case 0x07766CU: f_07766C(); return true;
    case 0x077698U: f_077698(); return true;
    case 0x0776E4U: f_0776E4(); return true;
    case 0x077704U: f_077704(); return true;
    case 0x077736U: f_077736(); return true;
    case 0x07777AU: f_07777A(); return true;
    case 0x07779AU: f_07779A(); return true;
    case 0x0777E0U: f_0777E0(); return true;
    case 0x07792AU: f_07792A(); return true;
    case 0x077932U: f_077932(); return true;
    case 0x077952U: f_077952(); return true;
    case 0x077A3AU: f_077A3A(); return true;
    case 0x0870F8U: f_0870F8(); return true;
    case 0x087126U: f_087126(); return true;
    case 0x0871E4U: f_0871E4(); return true;
    case 0x0871F4U: f_0871F4(); return true;
    case 0x08720EU: f_08720E(); return true;
    case 0x087588U: f_087588(); return true;
    case 0x087592U: f_087592(); return true;
    case 0x0875B2U: f_0875B2(); return true;
    case 0x087BE8U: f_087BE8(); return true;
    case 0x087C6EU: f_087C6E(); return true;
    case 0x087CA4U: f_087CA4(); return true;
    case 0x087D34U: f_087D34(); return true;
    case 0x087D54U: f_087D54(); return true;
    case 0x087D92U: f_087D92(); return true;
    case 0x087DB6U: f_087DB6(); return true;
    case 0x087DDEU: f_087DDE(); return true;
    case 0x087EF6U: f_087EF6(); return true;
    case 0x0880B0U: f_0880B0(); return true;
    case 0x088198U: f_088198(); return true;
    case 0x08827AU: f_08827A(); return true;
    case 0x088320U: f_088320(); return true;
    case 0x088336U: f_088336(); return true;
    case 0x088394U: f_088394(); return true;
    case 0x0883BAU: f_0883BA(); return true;
    case 0x088472U: f_088472(); return true;
    case 0x088496U: f_088496(); return true;
    case 0x08854EU: f_08854E(); return true;
    case 0x088576U: f_088576(); return true;
    case 0x0885EEU: f_0885EE(); return true;
    case 0x08864AU: f_08864A(); return true;
    case 0x0886C0U: f_0886C0(); return true;
    case 0x0887BEU: f_0887BE(); return true;
    case 0x088802U: f_088802(); return true;
    case 0x0889DAU: f_0889DA(); return true;
    case 0x088A76U: f_088A76(); return true;
    case 0x088B2AU: f_088B2A(); return true;
    case 0x088BF2U: f_088BF2(); return true;
    case 0x088C22U: f_088C22(); return true;
    case 0x0897A2U: f_0897A2(); return true;
    case 0x089814U: f_089814(); return true;
    case 0x0898F0U: f_0898F0(); return true;
    case 0x089934U: f_089934(); return true;
    case 0x08994CU: f_08994C(); return true;
    case 0x0899C4U: f_0899C4(); return true;
    case 0x089B04U: f_089B04(); return true;
    case 0x089B8EU: f_089B8E(); return true;
    case 0x08A21AU: f_08A21A(); return true;
    case 0x08A25CU: f_08A25C(); return true;
    case 0x08A2E0U: f_08A2E0(); return true;
    case 0x08A374U: f_08A374(); return true;
    case 0x08A418U: f_08A418(); return true;
    case 0x08A6D2U: f_08A6D2(); return true;
    case 0x08A76CU: f_08A76C(); return true;
    case 0x08A884U: f_08A884(); return true;
    case 0x08B87AU: f_08B87A(); return true;
    case 0x08B91EU: f_08B91E(); return true;
    case 0x08BBB8U: f_08BBB8(); return true;
    case 0x08BD66U: f_08BD66(); return true;
    case 0x08BDDEU: f_08BDDE(); return true;
    case 0x08BE8CU: f_08BE8C(); return true;
    case 0x08BE98U: f_08BE98(); return true;
    case 0x08BEB0U: f_08BEB0(); return true;
    case 0x08BEC8U: f_08BEC8(); return true;
    case 0x08BFB0U: f_08BFB0(); return true;
    case 0x08BFC4U: f_08BFC4(); return true;
    case 0x08BFD8U: f_08BFD8(); return true;
    case 0x08C024U: f_08C024(); return true;
    case 0x08C044U: f_08C044(); return true;
    case 0x08C084U: f_08C084(); return true;
    case 0x08C0BEU: f_08C0BE(); return true;
    case 0x08C100U: f_08C100(); return true;
    case 0x08C310U: f_08C310(); return true;
    case 0x08C39CU: f_08C39C(); return true;
    case 0x08C442U: f_08C442(); return true;
    case 0x08C496U: f_08C496(); return true;
    case 0x08C4B0U: f_08C4B0(); return true;
    case 0x08C534U: f_08C534(); return true;
    case 0x08C54EU: f_08C54E(); return true;
    case 0x08C566U: f_08C566(); return true;
    case 0x08C58AU: f_08C58A(); return true;
    case 0x08C5B0U: f_08C5B0(); return true;
    case 0x08C5CEU: f_08C5CE(); return true;
    case 0x08C5E6U: f_08C5E6(); return true;
    case 0x08CE16U: f_08CE16(); return true;
    case 0x08CE24U: f_08CE24(); return true;
    case 0x08CE32U: f_08CE32(); return true;
    case 0x08CE40U: f_08CE40(); return true;
    case 0x08CE4EU: f_08CE4E(); return true;
    case 0x08CE5CU: f_08CE5C(); return true;
    case 0x08CE6AU: f_08CE6A(); return true;
    case 0x08CE78U: f_08CE78(); return true;
    case 0x08CF58U: f_08CF58(); return true;
    case 0x08CF86U: f_08CF86(); return true;
    case 0x08CFA0U: f_08CFA0(); return true;
    case 0x08CFBCU: f_08CFBC(); return true;
    case 0x08CFE6U: f_08CFE6(); return true;
    case 0x08D004U: f_08D004(); return true;
    case 0x08D152U: f_08D152(); return true;
    case 0x08D170U: f_08D170(); return true;
    case 0x08D40AU: f_08D40A(); return true;
    case 0x08D436U: f_08D436(); return true;
    case 0x08D450U: f_08D450(); return true;
    case 0x08D484U: f_08D484(); return true;
    case 0x08D4ACU: f_08D4AC(); return true;
    case 0x08D4CAU: f_08D4CA(); return true;
    case 0x08D4EAU: f_08D4EA(); return true;
    case 0x08D500U: f_08D500(); return true;
    case 0x08D52EU: f_08D52E(); return true;
    case 0x08D54CU: f_08D54C(); return true;
    case 0x08D570U: f_08D570(); return true;
    case 0x08D584U: f_08D584(); return true;
    case 0x08D598U: f_08D598(); return true;
    case 0x08D5BCU: f_08D5BC(); return true;
    case 0x08D5F0U: f_08D5F0(); return true;
    case 0x08D61EU: f_08D61E(); return true;
    case 0x08D638U: f_08D638(); return true;
    case 0x08D684U: f_08D684(); return true;
    case 0x08D6D6U: f_08D6D6(); return true;
    case 0x08D714U: f_08D714(); return true;
    case 0x08D752U: f_08D752(); return true;
    case 0x08D768U: f_08D768(); return true;
    case 0x08D7BCU: f_08D7BC(); return true;
    case 0x08D7C2U: f_08D7C2(); return true;
    case 0x08D800U: f_08D800(); return true;
    case 0x08D81EU: f_08D81E(); return true;
    case 0x08D838U: f_08D838(); return true;
    case 0x08D870U: f_08D870(); return true;
    case 0x08D8AEU: f_08D8AE(); return true;
    case 0x08D8E0U: f_08D8E0(); return true;
    case 0x08D95AU: f_08D95A(); return true;
    case 0x08D988U: f_08D988(); return true;
    case 0x08D9CAU: f_08D9CA(); return true;
    case 0x08D9E8U: f_08D9E8(); return true;
    case 0x08DA0CU: f_08DA0C(); return true;
    case 0x08DA30U: f_08DA30(); return true;
    case 0x08DA72U: f_08DA72(); return true;
    case 0x08DAA2U: f_08DAA2(); return true;
    case 0x08DAC6U: f_08DAC6(); return true;
    case 0x08DAFAU: f_08DAFA(); return true;
    case 0x08DB8EU: f_08DB8E(); return true;
    case 0x08DBD6U: f_08DBD6(); return true;
    case 0x08DBFAU: f_08DBFA(); return true;
    case 0x08DC22U: f_08DC22(); return true;
    case 0x08DC46U: f_08DC46(); return true;
    case 0x08DC6AU: f_08DC6A(); return true;
    case 0x08DC8EU: f_08DC8E(); return true;
    case 0x08DCACU: f_08DCAC(); return true;
    case 0x08DCD0U: f_08DCD0(); return true;
    case 0x08DCFCU: f_08DCFC(); return true;
    case 0x08DD3AU: f_08DD3A(); return true;
    case 0x08DD56U: f_08DD56(); return true;
    case 0x08DD7CU: f_08DD7C(); return true;
    case 0x08DD9AU: f_08DD9A(); return true;
    case 0x08DDE2U: f_08DDE2(); return true;
    case 0x08DE08U: f_08DE08(); return true;
    case 0x08DE48U: f_08DE48(); return true;
    case 0x08DE6CU: f_08DE6C(); return true;
    case 0x08DE8AU: f_08DE8A(); return true;
    case 0x08DEA8U: f_08DEA8(); return true;
    case 0x08DEECU: f_08DEEC(); return true;
    case 0x08DF12U: f_08DF12(); return true;
    case 0x08DF74U: f_08DF74(); return true;
    case 0x08DFB0U: f_08DFB0(); return true;
    case 0x08DFCEU: f_08DFCE(); return true;
    case 0x08E010U: f_08E010(); return true;
    case 0x08E03AU: f_08E03A(); return true;
    case 0x08E0E2U: f_08E0E2(); return true;
    case 0x08E112U: f_08E112(); return true;
    case 0x08E1F2U: f_08E1F2(); return true;
    case 0x08E20EU: f_08E20E(); return true;
    case 0x08E21AU: f_08E21A(); return true;
    case 0x08E226U: f_08E226(); return true;
    case 0x08E232U: f_08E232(); return true;
    case 0x08E324U: f_08E324(); return true;
    case 0x08E338U: f_08E338(); return true;
    case 0x08E372U: f_08E372(); return true;
    case 0x08E412U: f_08E412(); return true;
    case 0x08E480U: f_08E480(); return true;
    case 0x08E734U: f_08E734(); return true;
    case 0x08E75EU: f_08E75E(); return true;
    case 0x08F352U: f_08F352(); return true;
    case 0x08F3ACU: f_08F3AC(); return true;
    case 0x08F3EEU: f_08F3EE(); return true;
    case 0x08F440U: f_08F440(); return true;
    case 0x08F47CU: f_08F47C(); return true;
    case 0x08F4ACU: f_08F4AC(); return true;
    case 0x08F4B8U: f_08F4B8(); return true;
    case 0x08F4E8U: f_08F4E8(); return true;
    case 0x08F52CU: f_08F52C(); return true;
    case 0x08F54EU: f_08F54E(); return true;
    case 0x08F5F2U: f_08F5F2(); return true;
    case 0x08F624U: f_08F624(); return true;
    case 0x08F666U: f_08F666(); return true;
    case 0x08F6AAU: f_08F6AA(); return true;
    case 0x08F6D4U: f_08F6D4(); return true;
    case 0x08F8BCU: f_08F8BC(); return true;
    case 0x08F8DEU: f_08F8DE(); return true;
    case 0x08F94CU: f_08F94C(); return true;
    case 0x08FD06U: f_08FD06(); return true;
    case 0x092C12U: f_092C12(); return true;
    case 0x092C38U: f_092C38(); return true;
    case 0x092C60U: f_092C60(); return true;
    case 0x092DD8U: f_092DD8(); return true;
    case 0x092E00U: f_092E00(); return true;
    case 0x092E58U: f_092E58(); return true;
    case 0x092F0CU: f_092F0C(); return true;
    case 0x092F6AU: f_092F6A(); return true;
    case 0x093034U: f_093034(); return true;
    case 0x093058U: f_093058(); return true;
    case 0x09308CU: f_09308C(); return true;
    case 0x093092U: f_093092(); return true;
    case 0x0930DAU: f_0930DA(); return true;
    case 0x093122U: f_093122(); return true;
    case 0x09316AU: f_09316A(); return true;
    case 0x0931BAU: f_0931BA(); return true;
    case 0x093248U: f_093248(); return true;
    case 0x093262U: f_093262(); return true;
    case 0x09327AU: f_09327A(); return true;
    case 0x0932A2U: f_0932A2(); return true;
    case 0x093318U: f_093318(); return true;
    case 0x093330U: f_093330(); return true;
    case 0x09334AU: f_09334A(); return true;
    case 0x0933AAU: f_0933AA(); return true;
    case 0x0933D2U: f_0933D2(); return true;
    case 0x093428U: f_093428(); return true;
    case 0x09348EU: f_09348E(); return true;
    case 0x0934A4U: f_0934A4(); return true;
    case 0x0934F4U: f_0934F4(); return true;
    case 0x09352CU: f_09352C(); return true;
    case 0x093546U: f_093546(); return true;
    case 0x0935A0U: f_0935A0(); return true;
    case 0x093614U: f_093614(); return true;
    case 0x093636U: f_093636(); return true;
    case 0x093676U: f_093676(); return true;
    case 0x093692U: f_093692(); return true;
    case 0x0936BEU: f_0936BE(); return true;
    case 0x093736U: f_093736(); return true;
    case 0x09373EU: f_09373E(); return true;
    case 0x093764U: f_093764(); return true;
    case 0x0937DCU: f_0937DC(); return true;
    case 0x0937ECU: f_0937EC(); return true;
    case 0x0937FCU: f_0937FC(); return true;
    case 0x09380CU: f_09380C(); return true;
    case 0x09381CU: f_09381C(); return true;
    case 0x093832U: f_093832(); return true;
    case 0x093848U: f_093848(); return true;
    case 0x093864U: f_093864(); return true;
    case 0x09387EU: f_09387E(); return true;
    case 0x0938AEU: f_0938AE(); return true;
    case 0x0938FAU: f_0938FA(); return true;
    case 0x09390AU: f_09390A(); return true;
    case 0x093966U: f_093966(); return true;
    case 0x093B08U: f_093B08(); return true;
    case 0x093B42U: f_093B42(); return true;
    case 0x093BBEU: f_093BBE(); return true;
    case 0x093BE0U: f_093BE0(); return true;
    case 0x093C20U: f_093C20(); return true;
    case 0x093C34U: f_093C34(); return true;
    case 0x093C3CU: f_093C3C(); return true;
    case 0x093C44U: f_093C44(); return true;
    case 0x093C56U: f_093C56(); return true;
    case 0x093CCEU: f_093CCE(); return true;
    case 0x093CFEU: f_093CFE(); return true;
    case 0x093D56U: f_093D56(); return true;
    case 0x093D7EU: f_093D7E(); return true;
    case 0x093DDAU: f_093DDA(); return true;
    case 0x093DECU: f_093DEC(); return true;
    case 0x093F00U: f_093F00(); return true;
    case 0x093FB0U: f_093FB0(); return true;
    case 0x093FC2U: f_093FC2(); return true;
    case 0x093FEAU: f_093FEA(); return true;
    case 0x09405EU: f_09405E(); return true;
    case 0x094074U: f_094074(); return true;
    case 0x09409EU: f_09409E(); return true;
    case 0x094100U: f_094100(); return true;
    case 0x094140U: f_094140(); return true;
    case 0x094152U: f_094152(); return true;
    case 0x0941B4U: f_0941B4(); return true;
    case 0x0941E0U: f_0941E0(); return true;
    case 0x094298U: f_094298(); return true;
    case 0x094350U: f_094350(); return true;
    case 0x0943BAU: f_0943BA(); return true;
    case 0x094466U: f_094466(); return true;
    case 0x0945C4U: f_0945C4(kFromElsewhere, kFromElsewhere); return true;
    case 0x09462EU: f_09462E(kFromElsewhere, kFromElsewhere); return true;
    case 0x094706U: f_094706(); return true;
    case 0x094782U: f_094782(); return true;
    case 0x09478EU: f_09478E(); return true;
    case 0x0947F0U: f_0947F0(); return true;
    case 0x094804U: f_094804(); return true;
    case 0x09482EU: f_09482E(); return true;
    case 0x09493AU: f_09493A(); return true;
    case 0x094996U: f_094996(); return true;
    case 0x0949B4U: f_0949B4(); return true;
    case 0x0949D2U: f_0949D2(); return true;
    case 0x096012U: f_096012(); return true;
    case 0x096068U: f_096068(); return true;
    case 0x0960FAU: f_0960FA(); return true;
    case 0x096128U: f_096128(); return true;
    case 0x09618CU: f_09618C(); return true;
    case 0x0961E2U: f_0961E2(); return true;
    case 0x0963C0U: f_0963C0(); return true;
    case 0x0963FEU: f_0963FE(); return true;
    case 0x096464U: f_096464(); return true;
    case 0x096488U: f_096488(); return true;
    case 0x0964BEU: f_0964BE(); return true;
    case 0x096514U: f_096514(); return true;
    case 0x096658U: f_096658(); return true;
    case 0x0966B6U: f_0966B6(); return true;
    case 0x0966CCU: f_0966CC(); return true;
    case 0x098FE6U: f_098FE6(); return true;
    case 0x099032U: f_099032(); return true;
    case 0x099062U: f_099062(); return true;
    case 0x099128U: f_099128(); return true;
    case 0x099142U: f_099142(); return true;
    case 0x0991BAU: f_0991BA(); return true;
    case 0x0991C4U: f_0991C4(); return true;
    case 0x0991DEU: f_0991DE(); return true;
    case 0x099284U: f_099284(); return true;
    case 0x099306U: f_099306(0x099306U); return true;
    case 0x09931EU: f_09931E(0x09931EU); return true;
    case 0x0994E0U: f_0994E0(); return true;
    case 0x09954EU: f_09954E(); return true;
    case 0x09966AU: f_09966A(); return true;
    case 0x099704U: f_099704(); return true;
    case 0x099746U: f_099746(0U); return true;
    case 0x099B3AU: f_099B3A(); return true;
    case 0x099BBCU: f_099BBC(); return true;
    case 0x09A310U: f_09A310(); return true;
    case 0x09DBF0U: f_09DBF0(); return true;
    case 0x09DD26U: f_09DD26(); return true;
    case 0x09DD68U: f_09DD68(); return true;
    case 0x09DE3AU: f_09DE3A(); return true;
    case 0x09DE68U: f_09DE68(); return true;
    case 0x09DEACU: f_09DEAC(); return true;
    case 0x09DED0U: f_09DED0(); return true;
    case 0x09DF34U: f_09DF34(); return true;
    case 0x09DF56U: f_09DF56(); return true;
    case 0x09DFE8U: f_09DFE8(); return true;
    case 0x09E010U: f_09E010(); return true;
    case 0x09E0EAU: f_09E0EA(); return true;
    case 0x09E0EEU: f_09E0EE(); return true;
    case 0x09E136U: f_09E136(); return true;
    case 0x09E1EAU: f_09E1EA(); return true;
    case 0x09E238U: f_09E238(); return true;
    case 0x09E2B8U: f_09E2B8(); return true;
    case 0x09E2CCU: f_09E2CC(); return true;
    case 0x09E2D8U: f_09E2D8(); return true;
    case 0x09E37EU: f_09E37E(); return true;
    case 0x09E458U: f_09E458(); return true;
    case 0x09E496U: f_09E496(); return true;
    case 0x09E55EU: f_09E55E(); return true;
    case 0x09E5FEU: f_09E5FE(); return true;
    case 0x09E660U: f_09E660(); return true;
    case 0x09E676U: f_09E676(); return true;
    case 0x09E6E6U: f_09E6E6(); return true;
    case 0x09E708U: f_09E708(); return true;
    case 0x09E74EU: f_09E74E(); return true;
    case 0x09E784U: f_09E784(); return true;
    case 0x09E7B6U: f_09E7B6(); return true;
    case 0x09E804U: f_09E804(); return true;
    case 0x09E8B2U: f_09E8B2(); return true;
    case 0x09E92CU: f_09E92C(); return true;
    case 0x09E954U: f_09E954(); return true;
    case 0x09E986U: f_09E986(); return true;
    case 0x09E9B0U: f_09E9B0(); return true;
    case 0x09EAD0U: f_09EAD0(); return true;
    case 0x09EB1EU: f_09EB1E(); return true;
    case 0x09EC06U: f_09EC06(); return true;
    case 0x09EC2AU: f_09EC2A(); return true;
    case 0x09EC42U: f_09EC42(); return true;
    case 0x09EC92U: f_09EC92(0U); return true;
    case 0x09ED5CU: f_09ED5C(); return true;
    case 0x09EDA4U: f_09EDA4(); return true;
    case 0x09EDBCU: f_09EDBC(); return true;
    case 0x09EDE8U: f_09EDE8(); return true;
    case 0x09EE10U: f_09EE10(); return true;
    case 0x09EE40U: f_09EE40(); return true;
    case 0x09EEBEU: f_09EEBE(); return true;
    case 0x09EEDEU: f_09EEDE(); return true;
    case 0x09F3C0U: f_09F3C0(); return true;
    case 0x09F3D6U: f_09F3D6(); return true;
    case 0x09F46CU: f_09F46C(); return true;
    case 0x09F4B4U: f_09F4B4(); return true;
    case 0x09F4C2U: f_09F4C2(kFromElsewhere); return true;
    case 0x09F4D8U: f_09F4D8(); return true;
    case 0x09F4E6U: f_09F4E6(); return true;
    case 0x09F4EEU: f_09F4EE(); return true;
    case 0x09F4F8U: f_09F4F8(kFromElsewhere); return true;
    case 0x09F512U: f_09F512(); return true;
    case 0x09F522U: f_09F522(); return true;
    case 0x09F534U: f_09F534(); return true;
    case 0x09F562U: f_09F562(); return true;
    case 0x09F574U: f_09F574(); return true;
    case 0x09F58EU: f_09F58E(); return true;
    case 0x09F5B6U: f_09F5B6(); return true;
    case 0x09F5CCU: f_09F5CC(); return true;
    case 0x09F5DEU: f_09F5DE(); return true;
    case 0x09F652U: f_09F652(); return true;
    case 0x09F74EU: f_09F74E(); return true;
    case 0x09F75EU: f_09F75E(); return true;
    case 0x09FF44U: f_09FF44(); return true;
    case 0x09FF66U: f_09FF66(); return true;
    case 0x09FFAAU: f_09FFAA(); return true;
    case 0x09FFF2U: f_09FFF2(); return true;
    case 0x0A0040U: f_0A0040(); return true;
    case 0x0A005EU: f_0A005E(); return true;
    case 0x0A0074U: f_0A0074(); return true;
    case 0x0A0092U: f_0A0092(); return true;
    case 0x0A0122U: f_0A0122(); return true;
    case 0x0A0168U: f_0A0168(); return true;
    case 0x0A0174U: f_0A0174(); return true;
    case 0x0A0192U: f_0A0192(); return true;
    case 0x0A01A8U: f_0A01A8(); return true;
    case 0x0A01C2U: f_0A01C2(); return true;
    case 0x0A01E0U: f_0A01E0(); return true;
    case 0x0A0200U: f_0A0200(); return true;
    case 0x0A022EU: f_0A022E(); return true;
    case 0x0A0238U: f_0A0238(); return true;
    case 0x0A027EU: f_0A027E(kFromElsewhere); return true;
    case 0x0A0320U: f_0A0320(); return true;
    case 0x0A032AU: f_0A032A(); return true;
    case 0x0A0398U: f_0A0398(); return true;
    case 0x0A03A8U: f_0A03A8(); return true;
    case 0x0A03C4U: f_0A03C4(); return true;
    case 0x0A03DCU: f_0A03DC(); return true;
    case 0x0A03F6U: f_0A03F6(); return true;
    case 0x0A040EU: f_0A040E(); return true;
    case 0x0A0428U: f_0A0428(); return true;
    case 0x0A0440U: f_0A0440(); return true;
    case 0x0A045EU: f_0A045E(); return true;
    case 0x0A061AU: f_0A061A(); return true;
    case 0x0A063CU: f_0A063C(); return true;
    case 0x0A0680U: f_0A0680(); return true;
    case 0x0A06ACU: f_0A06AC(); return true;
    case 0x0A070AU: f_0A070A(); return true;
    case 0x0A0762U: f_0A0762(); return true;
    case 0x0A07DAU: f_0A07DA(); return true;
    case 0x0A08A2U: f_0A08A2(); return true;
    case 0x0A08C6U: f_0A08C6(); return true;
    case 0x0A08DEU: f_0A08DE(); return true;
    case 0x0A091EU: f_0A091E(); return true;
    case 0x0A09CCU: f_0A09CC(); return true;
    case 0x0A09D6U: f_0A09D6(); return true;
    case 0x0A09EEU: f_0A09EE(); return true;
    case 0x0A0A10U: f_0A0A10(); return true;
    case 0x0A0A2AU: f_0A0A2A(); return true;
    case 0x0A0A5AU: f_0A0A5A(); return true;
    case 0x0A0A84U: f_0A0A84(); return true;
    case 0x0A0AB6U: f_0A0AB6(); return true;
    case 0x0A0D3AU: f_0A0D3A(); return true;
    case 0x0A0DAEU: f_0A0DAE(); return true;
    case 0x0A0E16U: f_0A0E16(); return true;
    case 0x0A2BFCU: f_0A2BFC(); return true;
    case 0x0A2C24U: f_0A2C24(); return true;
    case 0x0A2C34U: f_0A2C34(); return true;
    case 0x0A2C4EU: f_0A2C4E(); return true;
    case 0x0A2C92U: f_0A2C92(); return true;
    case 0x0A2CBAU: f_0A2CBA(); return true;
    case 0x0A2E14U: f_0A2E14(); return true;
    case 0x0A2E4EU: f_0A2E4E(); return true;
    case 0x0A2E50U: f_0A2E50(); return true;
    case 0x0A2E5CU: f_0A2E5C(); return true;
    case 0x0A2E90U: f_0A2E90(); return true;
    case 0x0A2EA2U: f_0A2EA2(); return true;
    case 0x0A2EA6U: f_0A2EA6(); return true;
    case 0x0A2EB4U: f_0A2EB4(); return true;
    case 0x0A2ECAU: f_0A2ECA(); return true;
    case 0x0A2ED8U: f_0A2ED8(); return true;
    case 0x0A2EEAU: f_0A2EEA(); return true;
    case 0x0A2EF4U: f_0A2EF4(); return true;
    case 0x0A2F0AU: f_0A2F0A(); return true;
    case 0x0A2F14U: f_0A2F14(); return true;
    case 0x0A2F26U: f_0A2F26(); return true;
    case 0x0A2F3AU: f_0A2F3A(); return true;
    case 0x0A2F50U: f_0A2F50(); return true;
    case 0x0A2F5AU: f_0A2F5A(); return true;
    case 0x0A2F70U: f_0A2F70(); return true;
    case 0x0A2F76U: f_0A2F76(); return true;
    case 0x0A2F8CU: f_0A2F8C(); return true;
    case 0x0A2F96U: f_0A2F96(); return true;
    case 0x0A2FB0U: f_0A2FB0(); return true;
    case 0x0A2FD4U: f_0A2FD4(); return true;
    case 0x0A2FEAU: f_0A2FEA(); return true;
    case 0x0A2FF4U: f_0A2FF4(); return true;
    case 0x0A300AU: f_0A300A(); return true;
    case 0x0A3010U: f_0A3010(); return true;
    case 0x0A3022U: f_0A3022(); return true;
    case 0x0A302CU: f_0A302C(); return true;
    case 0x0A303EU: f_0A303E(); return true;
    case 0x0A3054U: f_0A3054(); return true;
    case 0x0A308EU: f_0A308E(); return true;
    case 0x0A3098U: f_0A3098(); return true;
    case 0x0A30AAU: f_0A30AA(); return true;
    case 0x0A30B4U: f_0A30B4(); return true;
    case 0x0A30C6U: f_0A30C6(); return true;
    case 0x0A30D4U: f_0A30D4(); return true;
    case 0x0A30E0U: f_0A30E0(); return true;
    case 0x0A30EAU: f_0A30EA(); return true;
    case 0x0A30FCU: f_0A30FC(); return true;
    case 0x0A310EU: f_0A310E(); return true;
    case 0x0A3120U: f_0A3120(); return true;
    case 0x0A3132U: f_0A3132(); return true;
    case 0x0A3148U: f_0A3148(); return true;
    case 0x0A3186U: f_0A3186(); return true;
    case 0x0A3198U: f_0A3198(); return true;
    case 0x0A31A4U: f_0A31A4(); return true;
    case 0x0A3DDCU: f_0A3DDC(); return true;
    case 0x0A3DF8U: f_0A3DF8(); return true;
    case 0x0A43E4U: f_0A43E4(); return true;
    case 0x0A442EU: f_0A442E(); return true;
    case 0x0A444EU: f_0A444E(); return true;
    case 0x0A4458U: f_0A4458(); return true;
    case 0x0A4462U: f_0A4462(); return true;
    case 0x0A4480U: f_0A4480(); return true;
    case 0x0A4494U: f_0A4494(); return true;
    case 0x0A44A2U: f_0A44A2(); return true;
    case 0x0A44ACU: f_0A44AC(); return true;
    case 0x0A44C2U: f_0A44C2(); return true;
    case 0x0A44E2U: f_0A44E2(); return true;
    case 0x0A44F8U: f_0A44F8(); return true;
    case 0x0A450CU: f_0A450C(); return true;
    case 0x0A453AU: f_0A453A(); return true;
    case 0x0A456CU: f_0A456C(); return true;
    case 0x0A4582U: f_0A4582(); return true;
    case 0x0A45A2U: f_0A45A2(); return true;
    case 0x0A45C0U: f_0A45C0(); return true;
    case 0x0A4694U: f_0A4694(); return true;
    case 0x0A46C2U: f_0A46C2(); return true;
    case 0x0A46C6U: f_0A46C6(); return true;
    case 0x0A46D0U: f_0A46D0(); return true;
    case 0x0A46E6U: f_0A46E6(); return true;
    case 0x0A46FEU: f_0A46FE(); return true;
    case 0x0A4714U: f_0A4714(); return true;
    case 0x0A476CU: f_0A476C(); return true;
    case 0x0A4776U: f_0A4776(); return true;
    case 0x0A47D0U: f_0A47D0(); return true;
    case 0x0A4844U: f_0A4844(); return true;
    case 0x0A486EU: f_0A486E(); return true;
    case 0x0A4882U: f_0A4882(); return true;
    case 0x0A4886U: f_0A4886(); return true;
    case 0x0A4890U: f_0A4890(); return true;
    case 0x0A489EU: f_0A489E(); return true;
    case 0x0A49D6U: f_0A49D6(); return true;
    case 0x0A4A34U: f_0A4A34(); return true;
    case 0x0A4A3EU: f_0A4A3E(); return true;
    case 0x0A4A4EU: f_0A4A4E(); return true;
    case 0x0A4A5EU: f_0A4A5E(); return true;
    case 0x0A4A6EU: f_0A4A6E(); return true;
    case 0x0A4A92U: f_0A4A92(); return true;
    case 0x0A4AAEU: f_0A4AAE(); return true;
    case 0x0A4ACEU: f_0A4ACE(); return true;
    case 0x0A4ADEU: f_0A4ADE(); return true;
    case 0x0A4B10U: f_0A4B10(); return true;
    case 0x0A4B36U: f_0A4B36(); return true;
    case 0x0A4B5CU: f_0A4B5C(); return true;
    case 0x0A4B62U: f_0A4B62(); return true;
    case 0x0A4B88U: f_0A4B88(); return true;
    case 0x0A4B9CU: f_0A4B9C(); return true;
    case 0x0A4BC6U: f_0A4BC6(); return true;
    case 0x0A4BF6U: f_0A4BF6(); return true;
    case 0x0A4C72U: f_0A4C72(); return true;
    case 0x0A4C96U: f_0A4C96(); return true;
    case 0x0A4CCEU: f_0A4CCE(); return true;
    case 0x0A4D06U: f_0A4D06(); return true;
    case 0x0A4D22U: f_0A4D22(); return true;
    case 0x0A4D4EU: f_0A4D4E(); return true;
    case 0x0A4D7AU: f_0A4D7A(); return true;
    case 0x0A4D9AU: f_0A4D9A(); return true;
    case 0x0A4DCAU: f_0A4DCA(); return true;
    case 0x0A4E2CU: f_0A4E2C(); return true;
    case 0x0A4E88U: f_0A4E88(); return true;
    case 0x0A4FDCU: f_0A4FDC(); return true;
    case 0x0A5012U: f_0A5012(); return true;
    case 0x0A5020U: f_0A5020(); return true;
    case 0x0A502AU: f_0A502A(); return true;
    case 0x0A5044U: f_0A5044(); return true;
    case 0x0A5274U: f_0A5274(); return true;
    case 0x0A52AEU: f_0A52AE(kFromElsewhere); return true;
    case 0x0A55C8U: f_0A55C8(); return true;
    case 0x0A563AU: f_0A563A(); return true;
    case 0x0A5672U: f_0A5672(); return true;
    case 0x0A56ACU: f_0A56AC(); return true;
    case 0x0A56C4U: f_0A56C4(); return true;
    case 0x0A56F6U: f_0A56F6(); return true;
    case 0x0A5870U: f_0A5870(); return true;
    case 0x0A5908U: f_0A5908(); return true;
    case 0x0A5942U: f_0A5942(); return true;
    case 0x0A5964U: f_0A5964(); return true;
    case 0x0A5A0CU: f_0A5A0C(); return true;
    case 0x0A5A6CU: f_0A5A6C(); return true;
    case 0x0A5A9CU: f_0A5A9C(); return true;
    case 0x0A5AB4U: f_0A5AB4(); return true;
    case 0x0A5AD4U: f_0A5AD4(); return true;
    case 0x0A5AE8U: f_0A5AE8(); return true;
    case 0x0A5B76U: f_0A5B76(); return true;
    case 0x0A5B84U: f_0A5B84(); return true;
    case 0x0A5B8EU: f_0A5B8E(); return true;
    case 0x0A5B98U: f_0A5B98(); return true;
    case 0x0A5BCEU: f_0A5BCE(); return true;
    case 0x0A5C04U: f_0A5C04(); return true;
    case 0x0A5C26U: f_0A5C26(); return true;
    case 0x0A5C6CU: f_0A5C6C(); return true;
    case 0x0A5C84U: f_0A5C84(); return true;
    case 0x0A609CU: f_0A609C(); return true;
    case 0x0A60EEU: f_0A60EE(); return true;
    case 0x0A6142U: f_0A6142(); return true;
    case 0x0A6166U: f_0A6166(); return true;
    case 0x0A831EU: f_0A831E(); return true;
    case 0x0A83A4U: f_0A83A4(); return true;
    case 0x0A83F2U: f_0A83F2(); return true;
    case 0x0A8410U: f_0A8410(); return true;
    case 0x0A8500U: f_0A8500(); return true;
    case 0x0A852EU: f_0A852E(); return true;
    case 0x0A8536U: f_0A8536(); return true;
    case 0x0A854EU: f_0A854E(); return true;
    case 0x0A8572U: f_0A8572(); return true;
    case 0x0A8580U: f_0A8580(); return true;
    case 0x0A8596U: f_0A8596(); return true;
    case 0x0A85C0U: f_0A85C0(); return true;
    case 0x0A85C4U: f_0A85C4(); return true;
    case 0x0A8626U: f_0A8626(); return true;
    case 0x0A863CU: f_0A863C(); return true;
    case 0x0A8674U: f_0A8674(); return true;
    case 0x0A8688U: f_0A8688(); return true;
    case 0x0A869CU: f_0A869C(); return true;
    case 0x0A86B0U: f_0A86B0(); return true;
    case 0x0A86BEU: f_0A86BE(); return true;
    case 0x0A86EEU: f_0A86EE(); return true;
    case 0x0A8730U: f_0A8730(); return true;
    case 0x0A8744U: f_0A8744(); return true;
    case 0x0A8792U: f_0A8792(); return true;
    case 0x0A87D0U: f_0A87D0(); return true;
    case 0x0A87EAU: f_0A87EA(); return true;
    case 0x0A8818U: f_0A8818(); return true;
    case 0x0A8830U: f_0A8830(); return true;
    case 0x0A883EU: f_0A883E(); return true;
    case 0x0A884CU: f_0A884C(); return true;
    case 0x0A885CU: f_0A885C(); return true;
    case 0x0A889AU: f_0A889A(); return true;
    case 0x0A88B0U: f_0A88B0(); return true;
    case 0x0A88DEU: f_0A88DE(); return true;
    case 0x0A8908U: f_0A8908(); return true;
    case 0x0A8930U: f_0A8930(); return true;
    case 0x0A895EU: f_0A895E(); return true;
    case 0x0A8972U: f_0A8972(); return true;
    case 0x0A8986U: f_0A8986(); return true;
    case 0x0A899CU: f_0A899C(); return true;
    case 0x0A89EAU: f_0A89EA(); return true;
    case 0x0A8A2CU: f_0A8A2C(); return true;
    case 0x0A8A40U: f_0A8A40(); return true;
    case 0x0A8A54U: f_0A8A54(); return true;
    case 0x0A8A72U: f_0A8A72(); return true;
    case 0x0A8A7AU: f_0A8A7A(); return true;
    case 0x0A8AB2U: f_0A8AB2(); return true;
    case 0x0A8AF0U: f_0A8AF0(); return true;
    case 0x0A8B1EU: f_0A8B1E(); return true;
    case 0x0A8B22U: f_0A8B22(); return true;
    case 0x0A8B46U: f_0A8B46(); return true;
    case 0x0A963EU: f_0A963E(); return true;
    case 0x0A964AU: f_0A964A(); return true;
    case 0x0A97ECU: f_0A97EC(); return true;
    case 0x0A97F6U: f_0A97F6(); return true;
    case 0x0A9800U: f_0A9800(); return true;
    case 0x0A980CU: f_0A980C(); return true;
    case 0x0A9822U: f_0A9822(); return true;
    case 0x0A9866U: f_0A9866(); return true;
    case 0x0A9896U: f_0A9896(); return true;
    case 0x0A98B0U: f_0A98B0(); return true;
    case 0x0A98CEU: f_0A98CE(); return true;
    case 0x0A98E8U: f_0A98E8(); return true;
    case 0x0A990AU: f_0A990A(); return true;
    case 0x0A9924U: f_0A9924(); return true;
    case 0x0A9930U: f_0A9930(); return true;
    case 0x0A994EU: f_0A994E(); return true;
    case 0x0A9996U: f_0A9996(); return true;
    case 0x0A99B0U: f_0A99B0(); return true;
    case 0x0A99C6U: f_0A99C6(); return true;
    case 0x0A99F6U: f_0A99F6(); return true;
    case 0x0A9A10U: f_0A9A10(); return true;
    case 0x0A9A4AU: f_0A9A4A(); return true;
    case 0x0A9BE8U: f_0A9BE8(); return true;
    case 0x0A9C24U: f_0A9C24(); return true;
    case 0x0A9C4EU: f_0A9C4E(); return true;
    case 0x0A9CC8U: f_0A9CC8(); return true;
    case 0x0A9D30U: f_0A9D30(); return true;
    case 0x0A9D4AU: f_0A9D4A(); return true;
    case 0x0AA23CU: f_0AA23C(); return true;
    case 0x0AA2AAU: f_0AA2AA(); return true;
    case 0x0AA2E0U: f_0AA2E0(); return true;
    case 0x0AA31CU: f_0AA31C(); return true;
    case 0x0AA33EU: f_0AA33E(); return true;
    case 0x0AA3B8U: f_0AA3B8(); return true;
    case 0x0AA3D6U: f_0AA3D6(); return true;
    case 0x0AA456U: f_0AA456(); return true;
    case 0x0AA480U: f_0AA480(); return true;
    case 0x0AA4B2U: f_0AA4B2(); return true;
    case 0x0AA4CCU: f_0AA4CC(); return true;
    case 0x0AA4E2U: f_0AA4E2(); return true;
    case 0x0AA4F2U: f_0AA4F2(); return true;
    case 0x0AA4F6U: f_0AA4F6(); return true;
    case 0x0AA504U: f_0AA504(); return true;
    case 0x0AA548U: f_0AA548(); return true;
    case 0x0AA5AAU: f_0AA5AA(); return true;
    case 0x0AA5F2U: f_0AA5F2(); return true;
    case 0x0AA5FCU: f_0AA5FC(); return true;
    case 0x0AA608U: f_0AA608(); return true;
    case 0x0AA630U: f_0AA630(); return true;
    case 0x0AA67CU: f_0AA67C(); return true;
    case 0x0AA69CU: f_0AA69C(); return true;
    case 0x0AA6ACU: f_0AA6AC(left_by_scene_parts()); return true;
    case 0x0AA732U: f_0AA732(); return true;
    case 0x0AA74EU: f_0AA74E(); return true;
    case 0x0AA752U: f_0AA752(); return true;
    case 0x0AA7B0U: f_0AA7B0(); return true;
    case 0x0AA7B4U: f_0AA7B4(); return true;
    case 0x0AA7FCU: f_0AA7FC(); return true;
    case 0x0AA85AU: f_0AA85A(); return true;
    case 0x0AA8B8U: f_0AA8B8(); return true;
    case 0x0AA94AU: f_0AA94A(); return true;
    case 0x0AA964U: f_0AA964(); return true;
    case 0x0AA98AU: f_0AA98A(); return true;
    case 0x0AA9AEU: f_0AA9AE(); return true;
    case 0x0AA9D2U: f_0AA9D2(); return true;
    case 0x0AA9F6U: f_0AA9F6(); return true;
    case 0x0AAA1AU: f_0AAA1A(); return true;
    case 0x0AAA3EU: f_0AAA3E(); return true;
    case 0x0AAAD8U: f_0AAAD8(); return true;
    case 0x0AAAFCU: f_0AAAFC(); return true;
    case 0x0AAB2EU: f_0AAB2E(); return true;
    case 0x0AAB3EU: f_0AAB3E(); return true;
    case 0x0AAB86U: f_0AAB86(); return true;
    case 0x0AAB9EU: f_0AAB9E(); return true;
    case 0x0AABB4U: f_0AABB4(); return true;
    case 0x0ABA4AU: f_0ABA4A(); return true;
    case 0x0ABAEEU: f_0ABAEE(); return true;
    case 0x0ABAFEU: f_0ABAFE(); return true;
    case 0x0ABB2CU: f_0ABB2C(); return true;
    case 0x0ABB62U: f_0ABB62(); return true;
    case 0x0ABB82U: f_0ABB82(); return true;
    case 0x0ABB9CU: f_0ABB9C(); return true;
    case 0x0ABBC4U: f_0ABBC4(); return true;
    case 0x0ABC22U: f_0ABC22(); return true;
    case 0x0ABC30U: f_0ABC30(); return true;
    case 0x0ABCAEU: f_0ABCAE(); return true;
    case 0x0ABCB4U: f_0ABCB4(); return true;
    case 0x0ABD22U: f_0ABD22(); return true;
    case 0x0ABD52U: f_0ABD52(); return true;
    case 0x0ABDCEU: f_0ABDCE(); return true;
    case 0x0ABDEAU: f_0ABDEA(); return true;
    case 0x0ABE08U: f_0ABE08(); return true;
    case 0x0ABE58U: f_0ABE58(); return true;
    case 0x0ABEC4U: f_0ABEC4(); return true;
    case 0x0ABF1EU: f_0ABF1E(); return true;
    case 0x0ABF78U: f_0ABF78(); return true;
    case 0x0ABFECU: f_0ABFEC(); return true;
    case 0x0AC008U: f_0AC008(); return true;
    case 0x0AC01CU: f_0AC01C(); return true;
    case 0x0AC030U: f_0AC030(); return true;
    case 0x0AC0F8U: f_0AC0F8(); return true;
    case 0x0AC154U: f_0AC154(); return true;
    case 0x0AC19CU: f_0AC19C(); return true;
    case 0x0AC1DCU: f_0AC1DC(); return true;
    case 0x0AC28EU: f_0AC28E(); return true;
    case 0x0AC2F2U: f_0AC2F2(); return true;
    case 0x0AC376U: f_0AC376(); return true;
    case 0x0AC3A2U: f_0AC3A2(); return true;
    case 0x0AC3D4U: f_0AC3D4(); return true;
    case 0x0AC3DAU: f_0AC3DA(); return true;
    case 0x0AC3FEU: f_0AC3FE(); return true;
    case 0x0AC40AU: f_0AC40A(); return true;
    case 0x0AC42AU: f_0AC42A(); return true;
    case 0x0AC48AU: f_0AC48A(); return true;
    case 0x0AC4B6U: f_0AC4B6(); return true;
    case 0x0AC4E4U: f_0AC4E4(); return true;
    case 0x0AC502U: f_0AC502(); return true;
    case 0x0AC554U: f_0AC554(); return true;
    case 0x0AC572U: f_0AC572(); return true;
    case 0x0AC5C8U: f_0AC5C8(); return true;
    case 0x0AC602U: f_0AC602(); return true;
    case 0x0AC62EU: f_0AC62E(); return true;
    case 0x0AC662U: f_0AC662(); return true;
    case 0x0AC6B6U: f_0AC6B6(); return true;
    case 0x0AC754U: f_0AC754(); return true;
    case 0x0AC7D6U: f_0AC7D6(); return true;
    case 0x0AC884U: f_0AC884(); return true;
    case 0x0AC8D4U: f_0AC8D4(); return true;
    case 0x0AC8F0U: f_0AC8F0(); return true;
    case 0x0AC960U: f_0AC960(); return true;
    case 0x0AC9F8U: f_0AC9F8(); return true;
    case 0x0ACA08U: f_0ACA08(); return true;
    case 0x0ACA58U: f_0ACA58(); return true;
    case 0x0ACA6CU: f_0ACA6C(); return true;
    case 0x0ACABCU: f_0ACABC(); return true;
    case 0x0ACB1EU: f_0ACB1E(); return true;
    case 0x0ACB6EU: f_0ACB6E(); return true;
    case 0x0ACC2AU: f_0ACC2A(); return true;
    case 0x0ACC6EU: f_0ACC6E(); return true;
    case 0x0ACCAAU: f_0ACCAA(); return true;
    case 0x0ACCB4U: f_0ACCB4(); return true;
    case 0x0ACCF2U: f_0ACCF2(); return true;
    case 0x0ACD18U: f_0ACD18(); return true;
    case 0x0ACDA2U: f_0ACDA2(0U); return true;
    case 0x0ACDE2U: f_0ACDE2(); return true;
    case 0x0ACDF2U: f_0ACDF2(); return true;
    case 0x0ACEA8U: f_0ACEA8(); return true;
    case 0x0ACF78U: f_0ACF78(); return true;
    case 0x0ACFBEU: f_0ACFBE(); return true;
    case 0x0AD04AU: f_0AD04A(); return true;
    case 0x0AD13EU: f_0AD13E(); return true;
    case 0x0AD162U: f_0AD162(); return true;
    case 0x0AD18AU: f_0AD18A(); return true;
    case 0x0AD1B2U: f_0AD1B2(); return true;
    case 0x0AD1F0U: f_0AD1F0(); return true;
    case 0x0AEE76U: f_0AEE76(); return true;
    case 0x0AEF34U: f_0AEF34(); return true;
    case 0x0AEFA4U: f_0AEFA4(); return true;
    case 0x0AF03CU: f_0AF03C(); return true;
    case 0x0AF076U: f_0AF076(); return true;
    case 0x0AF130U: f_0AF130(); return true;
    case 0x0AF192U: f_0AF192(); return true;
    case 0x0AF1CCU: f_0AF1CC(); return true;
    case 0x0AF21CU: f_0AF21C(); return true;
    case 0x0AF2FEU: f_0AF2FE(); return true;
    case 0x0AF380U: f_0AF380(); return true;
    case 0x0AF452U: f_0AF452(); return true;
    case 0x0AF47EU: f_0AF47E(); return true;
    case 0x0AF500U: f_0AF500(); return true;
    case 0x0AF528U: f_0AF528(); return true;
    case 0x0AF588U: f_0AF588(); return true;
    case 0x0AF5EEU: f_0AF5EE(); return true;
    case 0x0AF662U: f_0AF662(); return true;
    case 0x0AF692U: f_0AF692(); return true;
    case 0x0AF6C4U: f_0AF6C4(); return true;
    case 0x0AF6D6U: f_0AF6D6(); return true;
    case 0x0AF736U: f_0AF736(); return true;
    case 0x0AF7F8U: f_0AF7F8(); return true;
    case 0x0AF808U: f_0AF808(); return true;
    case 0x0AF83EU: f_0AF83E(); return true;
    case 0x0AF8C0U: f_0AF8C0(); return true;
    case 0x0AF948U: f_0AF948(); return true;
    case 0x0AFA2EU: f_0AFA2E(); return true;
    case 0x0AFA9EU: f_0AFA9E(); return true;
    case 0x0AFAD6U: f_0AFAD6(); return true;
    case 0x0AFAFAU: f_0AFAFA(); return true;
    case 0x0AFB4AU: f_0AFB4A(); return true;
    case 0x0AFB60U: f_0AFB60(); return true;
    case 0x0AFB8AU: f_0AFB8A(); return true;
    case 0x0AFC00U: f_0AFC00(); return true;
    case 0x0AFC38U: f_0AFC38(); return true;
    case 0x0AFC5CU: f_0AFC5C(); return true;
    case 0x0AFCACU: f_0AFCAC(); return true;
    case 0x0AFCC2U: f_0AFCC2(); return true;
    case 0x0AFCF6U: f_0AFCF6(); return true;
    case 0x0AFD9AU: f_0AFD9A(); return true;
    case 0x0AFDD2U: f_0AFDD2(); return true;
    case 0x0AFDF6U: f_0AFDF6(); return true;
    case 0x0AFE60U: f_0AFE60(); return true;
    case 0x0AFEB0U: f_0AFEB0(); return true;
    case 0x0AFECAU: f_0AFECA(); return true;
    case 0x0AFF48U: f_0AFF48(); return true;
    case 0x0AFFAAU: f_0AFFAA(); return true;
    case 0x0AFFD8U: f_0AFFD8(); return true;
    case 0x0B0074U: f_0B0074(); return true;
    case 0x0B009CU: f_0B009C(); return true;
    case 0x0B00CAU: f_0B00CA(); return true;
    case 0x0B00E4U: f_0B00E4(); return true;
    case 0x0B014EU: f_0B014E(); return true;
    case 0x0B016EU: f_0B016E(); return true;
    case 0x0B01B8U: f_0B01B8(); return true;
    case 0x0B0208U: f_0B0208(); return true;
    case 0x0B029AU: f_0B029A(); return true;
    case 0x0B02B4U: f_0B02B4(); return true;
    case 0x0B0312U: f_0B0312(); return true;
    case 0x0B032EU: f_0B032E(); return true;
    case 0x0B03AAU: f_0B03AA(); return true;
    case 0x0B03F0U: f_0B03F0(); return true;
    case 0x0B0428U: f_0B0428(); return true;
    case 0x0B04C0U: f_0B04C0(); return true;
    case 0x0B051CU: f_0B051C(); return true;
    case 0x0B053EU: f_0B053E(); return true;
    case 0x0B0590U: f_0B0590(); return true;
    case 0x0B05FCU: f_0B05FC(); return true;
    case 0x0B0636U: f_0B0636(); return true;
    case 0x0B0666U: f_0B0666(); return true;
    case 0x0B06C6U: f_0B06C6(); return true;
    case 0x0B0798U: f_0B0798(); return true;
    case 0x0B07BAU: f_0B07BA(); return true;
    case 0x0B0808U: f_0B0808(); return true;
    case 0x0B0850U: f_0B0850(); return true;
    case 0x0B0880U: f_0B0880(); return true;
    case 0x0B08A8U: f_0B08A8(); return true;
    case 0x0B08FAU: f_0B08FA(); return true;
    case 0x0B0914U: f_0B0914(); return true;
    case 0x0B09F4U: f_0B09F4(); return true;
    case 0x0B0A0EU: f_0B0A0E(); return true;
    case 0x0B0A66U: f_0B0A66(); return true;
    case 0x0B0A82U: f_0B0A82(); return true;
    case 0x0B0B28U: f_0B0B28(); return true;
    case 0x0B0BB4U: f_0B0BB4(); return true;
    case 0x0B0C2CU: f_0B0C2C(); return true;
    case 0x0B0C8AU: f_0B0C8A(); return true;
    case 0x0B0C9EU: f_0B0C9E(); return true;
    case 0x0B0CEEU: f_0B0CEE(); return true;
    case 0x0B0D0CU: f_0B0D0C(); return true;
    case 0x0B0D1EU: f_0B0D1E(); return true;
    case 0x0B0D7EU: f_0B0D7E(); return true;
    case 0x0B0DA6U: f_0B0DA6(); return true;
    case 0x0B0DDEU: f_0B0DDE(); return true;
    case 0x0B0DF4U: f_0B0DF4(); return true;
    case 0x0B0E26U: f_0B0E26(); return true;
    case 0x0B0E72U: f_0B0E72(); return true;
    case 0x0B0ED6U: f_0B0ED6(); return true;
    case 0x0B0EF2U: f_0B0EF2(); return true;
    case 0x0B0F56U: f_0B0F56(); return true;
    case 0x0B0F6CU: f_0B0F6C(); return true;
    case 0x0B0FAAU: f_0B0FAA(); return true;
    case 0x0B0FCEU: f_0B0FCE(); return true;
    case 0x0B103AU: f_0B103A(); return true;
    case 0x0B1086U: f_0B1086(); return true;
    case 0x0B10C4U: f_0B10C4(); return true;
    case 0x0B1110U: f_0B1110(); return true;
    case 0x0B11E0U: f_0B11E0(); return true;
    case 0x0B12A0U: f_0B12A0(); return true;
    case 0x0B1360U: f_0B1360(); return true;
    case 0x0B1382U: f_0B1382(); return true;
    case 0x0B1438U: f_0B1438(); return true;
    case 0x0B146AU: f_0B146A(); return true;
    case 0x0B15AAU: f_0B15AA(); return true;
    case 0x0B15D4U: f_0B15D4(); return true;
    case 0x0B15DAU: f_0B15DA(); return true;
    case 0x0B1610U: f_0B1610(); return true;
    case 0x0B175EU: f_0B175E(); return true;
    case 0x0B17D0U: f_0B17D0(); return true;
    case 0x0B1862U: f_0B1862(); return true;
    case 0x0B18ACU: f_0B18AC(); return true;
    case 0x0B196EU: f_0B196E(); return true;
    case 0x0B27B8U: f_0B27B8(); return true;
    case 0x0B2844U: f_0B2844(); return true;
    case 0x0B288CU: f_0B288C(); return true;
    case 0x0B291EU: f_0B291E(); return true;
    case 0x0B299EU: f_0B299E(); return true;
    case 0x0B29AEU: f_0B29AE(); return true;
    case 0x0B5784U: f_0B5784(); return true;
    case 0x0B578EU: f_0B578E(); return true;
    case 0x0B5798U: f_0B5798(); return true;
    case 0x0B57AAU: f_0B57AA(); return true;
    case 0x0B57D0U: f_0B57D0(); return true;
    case 0x0B59F4U: f_0B59F4(); return true;
    case 0x0B5A10U: f_0B5A10(); return true;
    case 0x0B5A46U: f_0B5A46(); return true;
    case 0x0B5A86U: f_0B5A86(); return true;
    case 0x0B5A90U: f_0B5A90(); return true;
    case 0x0B5AAAU: f_0B5AAA(); return true;
    case 0x0B5B40U: f_0B5B40(); return true;
    case 0x0B5C40U: f_0B5C40(); return true;
    case 0x0B5C6EU: f_0B5C6E(); return true;
    case 0x0B5D56U: f_0B5D56(); return true;
    case 0x0B5D98U: f_0B5D98(); return true;
    case 0x0B5DB4U: f_0B5DB4(); return true;
    case 0x0B5E12U: f_0B5E12(); return true;
    case 0x0B5E2EU: f_0B5E2E(); return true;
    case 0x0B5E94U: f_0B5E94(); return true;
    case 0x0B5F7CU: f_0B5F7C(); return true;
    case 0x0B5FAAU: f_0B5FAA(); return true;
    case 0x0B6082U: f_0B6082(); return true;
    case 0x0B60E2U: f_0B60E2(); return true;
    case 0x0B612EU: f_0B612E(); return true;
    case 0x0B616EU: f_0B616E(); return true;
    case 0x0B61AEU: f_0B61AE(); return true;
    case 0x0B624EU: f_0B624E(); return true;
    case 0x0B6286U: f_0B6286(); return true;
    case 0x0B62A2U: f_0B62A2(); return true;
    case 0x0B62F2U: f_0B62F2(); return true;
    case 0x0B630EU: f_0B630E(); return true;
    case 0x0B63A6U: f_0B63A6(); return true;
    case 0x0B6476U: f_0B6476(); return true;
    case 0x0B6562U: f_0B6562(); return true;
    case 0x0B65DEU: f_0B65DE(); return true;
    case 0x0B6662U: f_0B6662(); return true;
    case 0x0B66A2U: f_0B66A2(); return true;
    case 0x0B66C8U: f_0B66C8(); return true;
    case 0x0B66FCU: f_0B66FC(); return true;
    case 0x0B788EU: f_0B788E(); return true;
    case 0x0B7958U: f_0B7958(); return true;
    case 0x0B7A02U: f_0B7A02(); return true;
    case 0x0B7A1AU: f_0B7A1A(); return true;
    case 0x0B7A94U: f_0B7A94(); return true;
    case 0x0B7AA0U: f_0B7AA0(); return true;
    case 0x0B7ACCU: f_0B7ACC(); return true;
    case 0x0B7B26U: f_0B7B26(); return true;
    case 0x0B7B3AU: f_0B7B3A(); return true;
    case 0x0B7C1AU: f_0B7C1A(); return true;
    case 0x0B7C3EU: f_0B7C3E(); return true;
    case 0x0B7C88U: f_0B7C88(); return true;
    case 0x0B7CAEU: f_0B7CAE(); return true;
    case 0x0B7D2AU: f_0B7D2A(); return true;
    case 0x0B7D72U: f_0B7D72(); return true;
    case 0x0B7DA4U: f_0B7DA4(); return true;
    case 0x0B7DF0U: f_0B7DF0(); return true;
    case 0x0B7E1EU: f_0B7E1E(); return true;
    case 0x0B7E66U: f_0B7E66(); return true;
    case 0x0B7E8CU: f_0B7E8C(); return true;
    case 0x0B7EF2U: f_0B7EF2(); return true;
    case 0x0B7F44U: f_0B7F44(); return true;
    case 0x0B7F6EU: f_0B7F6E(); return true;
    case 0x0B7FC0U: f_0B7FC0(); return true;
    case 0x0B7FDCU: f_0B7FDC(); return true;
    case 0x0B7FF2U: f_0B7FF2(); return true;
    case 0x0B8092U: f_0B8092(); return true;
    case 0x0B818EU: f_0B818E(); return true;
    case 0x0B81C6U: f_0B81C6(); return true;
    case 0x0B828CU: f_0B828C(); return true;
    case 0x0B8300U: f_0B8300(); return true;
    case 0x0B8FB0U: f_0B8FB0(); return true;
    case 0x0B8FD4U: f_0B8FD4(); return true;
    case 0x0B9850U: f_0B9850(); return true;
    case 0x0B98D8U: f_0B98D8(); return true;
    case 0x0B9918U: f_0B9918(); return true;
    case 0x0B99B2U: f_0B99B2(); return true;
    case 0x0B9A02U: f_0B9A02(); return true;
    case 0x0B9B36U: f_0B9B36(); return true;
    case 0x0B9B4EU: f_0B9B4E(); return true;
    case 0x0B9B9CU: f_0B9B9C(); return true;
    case 0x0B9C4EU: f_0B9C4E(); return true;
    case 0x0B9C62U: f_0B9C62(); return true;
    case 0x0B9C68U: f_0B9C68(); return true;
    case 0x0B9CF6U: f_0B9CF6(); return true;
    case 0x0BB4C6U: f_0BB4C6(); return true;
    case 0x0BB530U: f_0BB530(); return true;
    case 0x0BB784U: f_0BB784(); return true;
    case 0x0BB7AAU: f_0BB7AA(); return true;
    case 0x0BB7F4U: f_0BB7F4(); return true;
    case 0x0BB85AU: f_0BB85A(); return true;
    case 0x0BB888U: f_0BB888(); return true;
    case 0x0BB8AAU: f_0BB8AA(); return true;
    case 0x0BB8CCU: f_0BB8CC(); return true;
    case 0x0BB90EU: f_0BB90E(); return true;
    case 0x0BB926U: f_0BB926(); return true;
    case 0x0BB9E4U: f_0BB9E4(); return true;
    case 0x0BBA48U: f_0BBA48(); return true;
    case 0x0BBAC6U: f_0BBAC6(); return true;
    case 0x0BCA80U: f_0BCA80(); return true;
    case 0x0BCB6CU: f_0BCB6C(); return true;
    case 0x0BCC6CU: f_0BCC6C(); return true;
    case 0x0BCC82U: f_0BCC82(); return true;
    case 0x0BCCACU: f_0BCCAC(); return true;
    case 0x0BCD3CU: f_0BCD3C(); return true;
    case 0x0BCD44U: f_0BCD44(); return true;
    case 0x0BCD7CU: f_0BCD7C(); return true;
    case 0x0BCD9EU: f_0BCD9E(); return true;
    case 0x0BCDE2U: f_0BCDE2(); return true;
    case 0x0BD22AU: f_0BD22A(); return true;
    case 0x0BD254U: f_0BD254(); return true;
    case 0x0BD312U: f_0BD312(); return true;
    case 0x0BD35EU: f_0BD35E(); return true;
    case 0x0BD394U: f_0BD394(); return true;
    case 0x0BD3BEU: f_0BD3BE(); return true;
    case 0x0BD420U: f_0BD420(); return true;
    case 0x0BD44CU: f_0BD44C(); return true;
    case 0x0BD4B2U: f_0BD4B2(); return true;
    case 0x0BD50EU: f_0BD50E(); return true;
    case 0x0BD518U: f_0BD518(); return true;
    case 0x0BD54EU: f_0BD54E(); return true;
    case 0x0BD5BAU: f_0BD5BA(); return true;
    case 0x0BD5FCU: f_0BD5FC(); return true;
    case 0x0BDC34U: f_0BDC34(); return true;
    case 0x0BDC3CU: f_0BDC3C(); return true;
    case 0x0BE184U: f_0BE184(); return true;
    case 0x0BE1E6U: f_0BE1E6(); return true;
    case 0x0BE2C8U: f_0BE2C8(); return true;
    case 0x0BE5ECU: f_0BE5EC(); return true;
    case 0x0BE614U: f_0BE614(); return true;
    case 0x0BE6BCU: f_0BE6BC(); return true;
    case 0x0BE6D0U: f_0BE6D0(); return true;
    case 0x0BE716U: f_0BE716(); return true;
    case 0x0BE72CU: f_0BE72C(); return true;
    case 0x0BE752U: f_0BE752(); return true;
    case 0x0BE768U: f_0BE768(); return true;
    case 0x0BE784U: f_0BE784(); return true;
    case 0x0BE7DAU: f_0BE7DA(); return true;
    case 0x0BE7F0U: f_0BE7F0(); return true;
    case 0x0BF5A0U: f_0BF5A0(); return true;
    case 0x0BF682U: f_0BF682(); return true;
    case 0x0BF68CU: f_0BF68C(); return true;
    case 0x0BF69CU: f_0BF69C(); return true;
    case 0x0BF77AU: f_0BF77A(); return true;
    case 0x0BF7A2U: f_0BF7A2(); return true;
    case 0x0BF7E2U: f_0BF7E2(); return true;
    case 0x0BF80EU: f_0BF80E(); return true;
    case 0x0BF844U: f_0BF844(); return true;
    case 0x0BF884U: f_0BF884(); return true;
    case 0x0BF930U: f_0BF930(); return true;
    case 0x0BF94EU: f_0BF94E(); return true;
    case 0x0BF970U: f_0BF970(); return true;
    case 0x0BF97CU: f_0BF97C(); return true;
    case 0x0BF9BCU: f_0BF9BC(); return true;
    case 0x0BF9D8U: f_0BF9D8(); return true;
    case 0x0BF9ECU: f_0BF9EC(); return true;
    case 0x0BFA0AU: f_0BFA0A(); return true;
    case 0x0BFA36U: f_0BFA36(); return true;
    case 0x0BFA50U: f_0BFA50(); return true;
    case 0x0BFA70U: f_0BFA70(); return true;
    case 0x0BFA92U: f_0BFA92(); return true;
    case 0x0BFAAEU: f_0BFAAE(); return true;
    case 0x0BFB3CU: f_0BFB3C(); return true;
    case 0x0BFBB8U: f_0BFBB8(); return true;
    case 0x0BFBE6U: f_0BFBE6(); return true;
    case 0x0BFC26U: f_0BFC26(); return true;
    case 0x0BFC40U: f_0BFC40(); return true;
    case 0x0BFC82U: f_0BFC82(); return true;
    case 0x0BFCD6U: f_0BFCD6(); return true;
    case 0x0BFD3CU: f_0BFD3C(); return true;
    case 0x0BFD5EU: f_0BFD5E(); return true;
    case 0x0BFD82U: f_0BFD82(); return true;
    case 0x0BFDEAU: f_0BFDEA(); return true;
    case 0x0BFE3CU: f_0BFE3C(); return true;
    case 0x0BFE56U: f_0BFE56(); return true;
    case 0x0BFE9AU: f_0BFE9A(); return true;
    case 0x0BFEA6U: f_0BFEA6(); return true;
    case 0x0BFECAU: f_0BFECA(); return true;
    case 0x0BFED8U: f_0BFED8(); return true;
    case 0x0BFEE6U: f_0BFEE6(); return true;
    case 0x0BFEF4U: f_0BFEF4(); return true;
    case 0x0BFF12U: f_0BFF12(); return true;
    case 0x0BFF4EU: f_0BFF4E(); return true;
    case 0x0BFF62U: f_0BFF62(); return true;
    case 0x0BFF96U: f_0BFF96(); return true;
    case 0x0C005CU: f_0C005C(); return true;
    case 0x0C00E0U: f_0C00E0(); return true;
    case 0x0C013CU: f_0C013C(); return true;
    case 0x0C01A4U: f_0C01A4(); return true;
    case 0x0C01D6U: f_0C01D6(); return true;
    case 0x0C023AU: f_0C023A(); return true;
    case 0x0C02D2U: f_0C02D2(); return true;
    case 0x0C0364U: f_0C0364(); return true;
    case 0x0C038EU: f_0C038E(); return true;
    case 0x0C03A6U: f_0C03A6(); return true;
    case 0x0C03EEU: f_0C03EE(); return true;
    case 0x0C043CU: f_0C043C(); return true;
    case 0x0C0484U: f_0C0484(); return true;
    case 0x0C04F0U: f_0C04F0(); return true;
    case 0x0C053EU: f_0C053E(); return true;
    case 0x0C0586U: f_0C0586(); return true;
    case 0x0C05C2U: f_0C05C2(); return true;
    case 0x0C05E4U: f_0C05E4(); return true;
    case 0x0C062EU: f_0C062E(); return true;
    case 0x0C06B0U: f_0C06B0(); return true;
    case 0x0C06ECU: f_0C06EC(); return true;
    case 0x0C0726U: f_0C0726(); return true;
    case 0x0C0752U: f_0C0752(); return true;
    case 0x0C0782U: f_0C0782(); return true;
    case 0x0C0920U: f_0C0920(); return true;
    case 0x0C098AU: f_0C098A(); return true;
    case 0x0C09A4U: f_0C09A4(); return true;
    case 0x0C09ECU: f_0C09EC(); return true;
    case 0x0C0A2EU: f_0C0A2E(); return true;
    case 0x0C1526U: f_0C1526(); return true;
    case 0x0C15DEU: f_0C15DE(); return true;
    case 0x0C15F6U: f_0C15F6(); return true;
    case 0x0C1616U: f_0C1616(); return true;
    case 0x0C162EU: f_0C162E(); return true;
    case 0x0C1646U: f_0C1646(); return true;
    case 0x0C1668U: f_0C1668(); return true;
    case 0x0C16B0U: f_0C16B0(); return true;
    case 0x0C16F8U: f_0C16F8(); return true;
    case 0x0C1700U: f_0C1700(); return true;
    case 0x0C1744U: f_0C1744(); return true;
    case 0x0C1756U: f_0C1756(); return true;
    case 0x0C17A0U: f_0C17A0(); return true;
    case 0x0C17C0U: f_0C17C0(); return true;
    case 0x0C182AU: f_0C182A(); return true;
    case 0x0C1866U: f_0C1866(); return true;
    case 0x0C18DAU: f_0C18DA(); return true;
    case 0x0C1944U: f_0C1944(); return true;
    case 0x0C1A3AU: f_0C1A3A(); return true;
    case 0x0C1A48U: f_0C1A48(); return true;
    case 0x0C1A62U: f_0C1A62(); return true;
    case 0x0C1A9CU: f_0C1A9C(); return true;
    case 0x0C1B7AU: f_0C1B7A(); return true;
    case 0x0C1B9AU: f_0C1B9A(); return true;
    case 0x0C1BD8U: f_0C1BD8(); return true;
    case 0x0C1C08U: f_0C1C08(); return true;
    case 0x0C1C50U: f_0C1C50(); return true;
    case 0x0C1CB4U: f_0C1CB4(); return true;
    case 0x0C1CE8U: f_0C1CE8(); return true;
    case 0x0C1D0AU: f_0C1D0A(); return true;
    case 0x0C1D2AU: f_0C1D2A(); return true;
    case 0x0C20DAU: f_0C20DA(); return true;
    case 0x0C2122U: f_0C2122(); return true;
    case 0x0C220EU: f_0C220E(); return true;
    case 0x0C3704U: f_0C3704(); return true;
    case 0x0C373EU: f_0C373E(); return true;
    case 0x0C3778U: f_0C3778(); return true;
    case 0x0C37B2U: f_0C37B2(); return true;
    case 0x0C37D6U: f_0C37D6(kFromElsewhere); return true;
    case 0x0C3804U: f_0C3804(kFromElsewhere, kFromElsewhere); return true;
    case 0x0C3850U: f_0C3850(); return true;
    case 0x0C3886U: f_0C3886(); return true;
    case 0x0C38BCU: f_0C38BC(); return true;
    case 0x0C38FEU: f_0C38FE(kFromElsewhere, kFromElsewhere); return true;
    case 0x0C3930U: f_0C3930(); return true;
    case 0x0C394AU: f_0C394A(); return true;
    case 0x0C3994U: f_0C3994(); return true;
    case 0x0C39B8U: f_0C39B8(kFromElsewhere); return true;
    case 0x0C39CEU: f_0C39CE(kFromElsewhere); return true;
    case 0x0C39F4U: f_0C39F4(kFromElsewhere, kFromElsewhere); return true;
    case 0x0C3A0AU: f_0C3A0A(kFromElsewhere, kFromElsewhere); return true;
    case 0x0C3AB2U: f_0C3AB2(); return true;
    case 0x0C3ADEU: f_0C3ADE(); return true;
    case 0x0C3B14U: f_0C3B14(); return true;
    case 0x0C3B4EU: f_0C3B4E(); return true;
    case 0x0C3B72U: f_0C3B72(); return true;
    case 0x0C3B88U: f_0C3B88(); return true;
    case 0x0C3BC6U: f_0C3BC6(); return true;
    case 0x0C3C24U: f_0C3C24(); return true;
    case 0x0C3C48U: f_0C3C48(); return true;
    case 0x0C3C82U: f_0C3C82(); return true;
    case 0x0C3CB6U: f_0C3CB6(); return true;
    case 0x0C3CCCU: f_0C3CCC(); return true;
    case 0x0C3D06U: f_0C3D06(); return true;
    case 0x0C3D20U: f_0C3D20(); return true;
    case 0x0C3D66U: f_0C3D66(); return true;
    case 0x0C3DC0U: f_0C3DC0(); return true;
    case 0x0C3DE4U: f_0C3DE4(); return true;
    case 0x0C3DFAU: f_0C3DFA(); return true;
    case 0x0C3E54U: f_0C3E54(); return true;
    case 0x0C3E8AU: f_0C3E8A(); return true;
    case 0x0C3EC0U: f_0C3EC0(); return true;
    case 0x0C3EFAU: f_0C3EFA(); return true;
    case 0x0C3F34U: f_0C3F34(); return true;
    case 0x0C3F6EU: f_0C3F6E(); return true;
    case 0x0C3F92U: f_0C3F92(); return true;
    case 0x0C3FC0U: f_0C3FC0(); return true;
    case 0x0C400CU: f_0C400C(); return true;
    case 0x0C4030U: f_0C4030(); return true;
    case 0x0C404AU: f_0C404A(); return true;
    case 0x0C4076U: f_0C4076(); return true;
    case 0x0C408CU: f_0C408C(); return true;
    case 0x0C4178U: f_0C4178(); return true;
    case 0x0C4194U: f_0C4194(); return true;
    case 0x0C41AAU: f_0C41AA(); return true;
    case 0x0C422EU: f_0C422E(); return true;
    case 0x0C4270U: f_0C4270(); return true;
    case 0x0C42C4U: f_0C42C4(kFromElsewhere); return true;
    case 0x0C4352U: f_0C4352(kFromElsewhere, kFromElsewhere); return true;
    case 0x0C43D0U: f_0C43D0(); return true;
    case 0x0C43F4U: f_0C43F4(); return true;
    case 0x0C44B2U: f_0C44B2(); return true;
    case 0x0C44CAU: f_0C44CA(); return true;
    case 0x0C450EU: f_0C450E(); return true;
    case 0x0C4532U: f_0C4532(); return true;
    case 0x0C537AU: f_0C537A(); return true;
    case 0x0C5382U: f_0C5382(); return true;
    case 0x0C5418U: f_0C5418(); return true;
    case 0x0C5480U: f_0C5480(); return true;
    case 0x0C54A4U: f_0C54A4(); return true;
    case 0x0C54C6U: f_0C54C6(); return true;
    case 0x0C54E8U: f_0C54E8(); return true;
    case 0x0C550AU: f_0C550A(); return true;
    case 0x0C553EU: f_0C553E(); return true;
    case 0x0C554CU: f_0C554C(); return true;
    case 0x0C558CU: f_0C558C(); return true;
    case 0x0C55CCU: f_0C55CC(); return true;
    case 0x0C560CU: f_0C560C(); return true;
    case 0x0C568EU: f_0C568E(); return true;
    case 0x0C56EEU: f_0C56EE(); return true;
    case 0x0C5718U: f_0C5718(); return true;
    case 0x0C5774U: f_0C5774(0U); return true;
    case 0x0C5780U: f_0C5780(0U); return true;
    case 0x0C5828U: f_0C5828(); return true;
    case 0x0C5874U: f_0C5874(); return true;
    case 0x0C6248U: f_0C6248(); return true;
    case 0x0C624CU: f_0C624C(); return true;
    case 0x0C62F6U: f_0C62F6(); return true;
    case 0x0C633EU: f_0C633E(); return true;
    case 0x0C639AU: f_0C639A(); return true;
    case 0x0C63DCU: f_0C63DC(); return true;
    case 0x0C63FEU: f_0C63FE(); return true;
    case 0x0C6454U: f_0C6454(); return true;
    case 0x0C6492U: f_0C6492(); return true;
    case 0x0C64B8U: f_0C64B8(); return true;
    case 0x0C6504U: f_0C6504(); return true;
    case 0x0C652CU: f_0C652C(); return true;
    case 0x0C6584U: f_0C6584(); return true;
    case 0x0C65EEU: f_0C65EE(); return true;
    case 0x0C662AU: f_0C662A(); return true;
    case 0x0C6636U: f_0C6636(); return true;
    case 0x0C66F0U: f_0C66F0(); return true;
    case 0x0C6706U: f_0C6706(); return true;
    case 0x0C681EU: f_0C681E(); return true;
    case 0x0C682EU: f_0C682E(); return true;
    case 0x0C6858U: f_0C6858(); return true;
    case 0x0C6960U: f_0C6960(); return true;
    case 0x0C69AEU: f_0C69AE(); return true;
    case 0x0C69CEU: f_0C69CE(); return true;
    case 0x0C6A40U: f_0C6A40(); return true;
    case 0x0C6A78U: f_0C6A78(); return true;
    case 0x0C6C84U: f_0C6C84(); return true;
    case 0x0C6CEAU: f_0C6CEA(); return true;
    case 0x0C6D86U: f_0C6D86(); return true;
    case 0x0C6DAEU: f_0C6DAE(); return true;
    case 0x0C738AU: f_0C738A(); return true;
    case 0x0C73D0U: f_0C73D0(); return true;
    case 0x0C73F4U: f_0C73F4(); return true;
    case 0x0C740AU: f_0C740A(); return true;
    case 0x0C742EU: f_0C742E(); return true;
    case 0x0C7444U: f_0C7444(); return true;
    case 0x0C749AU: f_0C749A(); return true;
    case 0x0C74CAU: f_0C74CA(); return true;
    case 0x0C7574U: f_0C7574(0U, 0U, kLayer0Scroll); return true;
    case 0x0C75B4U: f_0C75B4(0U, 0U, kLayer0Scroll); return true;
    case 0x0C75CEU: f_0C75CE(); return true;
    case 0x0C75E4U: f_0C75E4(); return true;
    case 0x0C7648U: f_0C7648(0U, 0U, kLayer0Scroll); return true;
    case 0x0C7654U: f_0C7654(0U, 0U, kLayer0Scroll); return true;
    case 0x0C766EU: f_0C766E(); return true;
    case 0x0C7684U: f_0C7684(); return true;
    case 0x0C76E8U: f_0C76E8(0U, 0U, kLayer0Scroll); return true;
    case 0x0C76F4U: f_0C76F4(0U, 0U, kLayer0Scroll); return true;
    case 0x0C773EU: f_0C773E(); return true;
    case 0x0C776EU: f_0C776E(); return true;
    case 0x0C7786U: f_0C7786(); return true;
    case 0x0C779CU: f_0C779C(); return true;
    case 0x0C77E8U: f_0C77E8(); return true;
    case 0x0C781AU: f_0C781A(0U, 0U, kLayer0Scroll); return true;
    case 0x0C782CU: f_0C782C(0U, 0U, kLayer0Scroll); return true;
    case 0x0C7886U: f_0C7886(0U, 0U, kLayer0Scroll); return true;
    case 0x0C78A6U: f_0C78A6(0U); return true;
    case 0x0C792AU: f_0C792A(); return true;
    case 0x0C799AU: f_0C799A(); return true;
    case 0x0C79A2U: f_0C79A2(); return true;
    case 0x0C79AAU: f_0C79AA(); return true;
    case 0x0C79F0U: f_0C79F0(); return true;
    case 0x0C8176U: f_0C8176(); return true;
    case 0x0C81C2U: f_0C81C2(); return true;
    case 0x0C8242U: f_0C8242(); return true;
    case 0x0C88D4U: f_0C88D4(); return true;
    case 0x0C8A70U: f_0C8A70(); return true;
    case 0x0C8A7CU: f_0C8A7C(); return true;
    case 0x0C8B88U: f_0C8B88(); return true;
    case 0x0C8C9CU: f_0C8C9C(); return true;
    case 0x0C8CDAU: f_0C8CDA(); return true;
    case 0x0C8CE6U: f_0C8CE6(); return true;
    case 0x0C8CF2U: f_0C8CF2(); return true;
    case 0x0C8CFEU: f_0C8CFE(); return true;
    case 0x0C8D20U: f_0C8D20(); return true;
    case 0x0C8DDAU: f_0C8DDA(); return true;
    case 0x0C8E16U: f_0C8E16(); return true;
    case 0x0C8E76U: f_0C8E76(); return true;
    case 0x0C8EF2U: f_0C8EF2(); return true;
    case 0x0C8F82U: f_0C8F82(); return true;
    case 0x0C8F9AU: f_0C8F9A(); return true;
    case 0x0C8FD6U: f_0C8FD6(); return true;
    case 0x0C90D4U: f_0C90D4(); return true;
    case 0x0C9164U: f_0C9164(); return true;
    case 0x0C9194U: f_0C9194(); return true;
    case 0x0C91C4U: f_0C91C4(); return true;
    case 0x0C91F4U: f_0C91F4(); return true;
    case 0x0C9212U: f_0C9212(); return true;
    case 0x0C9242U: f_0C9242(); return true;
    case 0x0C925AU: f_0C925A(); return true;
    case 0x0C9268U: f_0C9268(); return true;
    case 0x0C9290U: f_0C9290(); return true;
    case 0x0C92A2U: f_0C92A2(); return true;
    case 0x0C92E0U: f_0C92E0(); return true;
    case 0x0C92F4U: f_0C92F4(); return true;
    case 0x0C9366U: f_0C9366(); return true;
    case 0x0C93BCU: f_0C93BC(); return true;
    case 0x0C9482U: f_0C9482(); return true;
    case 0x0C94A6U: f_0C94A6(); return true;
    case 0x0C9526U: f_0C9526(); return true;
    case 0x0C9656U: f_0C9656(); return true;
    case 0x0C967CU: f_0C967C(); return true;
    case 0x0C96B8U: f_0C96B8(); return true;
    case 0x0CA68CU: f_0CA68C(); return true;
    case 0x0CA6E2U: f_0CA6E2(); return true;
    case 0x0CBF16U: f_0CBF16(); return true;
    case 0x0CBF5AU: f_0CBF5A(); return true;
    case 0x0CBFAAU: f_0CBFAA(); return true;
    case 0x0CC18AU: f_0CC18A(); return true;
    case 0x0CC1D4U: f_0CC1D4(); return true;
    case 0x0CC1F0U: f_0CC1F0(); return true;
    case 0x0CC210U: f_0CC210(); return true;
    case 0x0CC218U: f_0CC218(); return true;
    case 0x0CC27AU: f_0CC27A(); return true;
    case 0x0CC432U: f_0CC432(); return true;
    case 0x0CC47CU: f_0CC47C(); return true;
    case 0x0CD326U: f_0CD326(); return true;
    case 0x0CD350U: f_0CD350(); return true;
    case 0x0CD364U: f_0CD364(); return true;
    case 0x0CD392U: f_0CD392(); return true;
    case 0x0CD526U: f_0CD526(); return true;
    case 0x0CD55EU: f_0CD55E(); return true;
    case 0x0CD678U: f_0CD678(); return true;
    case 0x0CD74EU: f_0CD74E(); return true;
    case 0x0CD7BAU: f_0CD7BA(); return true;
    case 0x0CD7F2U: f_0CD7F2(); return true;
    case 0x0CD84AU: f_0CD84A(); return true;
    case 0x0CD870U: f_0CD870(); return true;
    case 0x0CD94CU: f_0CD94C(); return true;
    case 0x0CD960U: f_0CD960(); return true;
    case 0x0CD982U: f_0CD982(); return true;
    case 0x0CD996U: f_0CD996(); return true;
    case 0x0CD9BCU: f_0CD9BC(); return true;
    case 0x0CD9D4U: f_0CD9D4(); return true;
    case 0x0CDA88U: f_0CDA88(); return true;
    case 0x0CDAD6U: f_0CDAD6(); return true;
    case 0x0CDAF2U: f_0CDAF2(); return true;
    case 0x0CDB7EU: f_0CDB7E(); return true;
    case 0x0CDBD4U: f_0CDBD4(); return true;
    case 0x0CDC44U: f_0CDC44(); return true;
    case 0x0CDDCAU: f_0CDDCA(); return true;
    case 0x0CDE14U: f_0CDE14(); return true;
    case 0x0CDE50U: f_0CDE50(); return true;
    case 0x0CDF2CU: f_0CDF2C(); return true;
    case 0x0CDF4AU: f_0CDF4A(); return true;
    case 0x0CE014U: f_0CE014(); return true;
    case 0x0CE282U: f_0CE282(); return true;
    case 0x0CE2E2U: f_0CE2E2(); return true;
    case 0x0CE312U: f_0CE312(); return true;
    case 0x0CE336U: f_0CE336(); return true;
    case 0x0CE370U: f_0CE370(); return true;
    case 0x0CE3A8U: f_0CE3A8(); return true;
    case 0x0CE3D8U: f_0CE3D8(); return true;
    case 0x0CE446U: f_0CE446(); return true;
    case 0x0CE49EU: f_0CE49E(); return true;
    case 0x0CE4C4U: f_0CE4C4(); return true;
    case 0x0CE56CU: f_0CE56C(); return true;
    case 0x0CF166U: f_0CF166(); return true;
    case 0x0CF2C0U: f_0CF2C0(); return true;
    case 0x0CF39CU: f_0CF39C(); return true;
    case 0x0CF4A6U: f_0CF4A6(); return true;
    case 0x0CF558U: f_0CF558(); return true;
    case 0x0CF5A4U: f_0CF5A4(); return true;
    case 0x0CF5E6U: f_0CF5E6(); return true;
    case 0x0CF5F2U: f_0CF5F2(); return true;
    case 0x0CF610U: f_0CF610(); return true;
    case 0x0CF6B6U: f_0CF6B6(); return true;
    case 0x0CF6F0U: f_0CF6F0(); return true;
    case 0x0CF842U: f_0CF842(); return true;
    case 0x0CF87CU: f_0CF87C(); return true;
    case 0x0CF948U: f_0CF948(); return true;
    case 0x0CF954U: f_0CF954(); return true;
    case 0x0CF970U: f_0CF970(); return true;
    case 0x0CF9A8U: f_0CF9A8(); return true;
    case 0x0CF9D0U: f_0CF9D0(); return true;
    case 0x0CFAB8U: f_0CFAB8(); return true;
    case 0x0CFACEU: f_0CFACE(); return true;
    case 0x0CFB48U: f_0CFB48(); return true;
    case 0x0CFB74U: f_0CFB74(); return true;
    case 0x0CFBE6U: f_0CFBE6(); return true;
    case 0x0CFC28U: f_0CFC28(); return true;
    case 0x0CFC76U: f_0CFC76(); return true;
    case 0x0CFC8CU: f_0CFC8C(); return true;
    case 0x0CFCD4U: f_0CFCD4(); return true;
    case 0x0CFD14U: f_0CFD14(0U); return true;
    case 0x0CFE50U: f_0CFE50(); return true;
    case 0x0CFE80U: f_0CFE80(); return true;
    case 0x0CFE98U: f_0CFE98(); return true;
    case 0x0CFF18U: f_0CFF18(); return true;
    case 0x0CFF68U: f_0CFF68(); return true;
    case 0x0D025CU: f_0D025C(); return true;
    case 0x0D02BCU: f_0D02BC(); return true;
    case 0x0D0438U: f_0D0438(); return true;
    case 0x0D0492U: f_0D0492(); return true;
    case 0x0D04F0U: f_0D04F0(); return true;
    case 0x0D0520U: f_0D0520(); return true;
    case 0x0D0538U: f_0D0538(); return true;
    case 0x0D0572U: f_0D0572(); return true;
    case 0x0D1FC4U: f_0D1FC4(); return true;
    case 0x0D2064U: f_0D2064(); return true;
    case 0x0D20C2U: f_0D20C2(); return true;
    case 0x0D21E2U: f_0D21E2(); return true;
    case 0x0D224CU: f_0D224C(); return true;
    case 0x0D2290U: f_0D2290(); return true;
    case 0x0D2304U: f_0D2304(); return true;
    case 0x0D2372U: f_0D2372(); return true;
    case 0x0D2378U: f_0D2378(); return true;
    case 0x0D238AU: f_0D238A(); return true;
    case 0x0D2430U: f_0D2430(); return true;
    case 0x0D244AU: f_0D244A(); return true;
    case 0x0D24ECU: f_0D24EC(); return true;
    case 0x0D2502U: f_0D2502(); return true;
    case 0x0D250CU: f_0D250C(); return true;
    case 0x0D25DAU: f_0D25DA(); return true;
    case 0x0D2662U: f_0D2662(); return true;
    case 0x0D2786U: f_0D2786(); return true;
    case 0x0D2800U: f_0D2800(); return true;
    case 0x0D2A18U: f_0D2A18(); return true;
    case 0x0D2A60U: f_0D2A60(); return true;
    case 0x0D2ABEU: f_0D2ABE(); return true;
    case 0x0D2AF6U: f_0D2AF6(); return true;
    case 0x0D2B2EU: f_0D2B2E(); return true;
    case 0x0D2B68U: f_0D2B68(); return true;
    case 0x0D2BE0U: f_0D2BE0(); return true;
    case 0x0D2C10U: f_0D2C10(); return true;
    case 0x0D2C28U: f_0D2C28(); return true;
    case 0x0D2C5CU: f_0D2C5C(); return true;
    case 0x0D2CB0U: f_0D2CB0(); return true;
    case 0x0D2CDEU: f_0D2CDE(); return true;
    case 0x0D2D42U: f_0D2D42(); return true;
    case 0x0D2D7AU: f_0D2D7A(); return true;
    case 0x0D2D9AU: f_0D2D9A(); return true;
    case 0x0D2DCEU: f_0D2DCE(); return true;
    case 0x0D2DE6U: f_0D2DE6(); return true;
    case 0x0D2EFCU: f_0D2EFC(); return true;
    case 0x0D2F5AU: f_0D2F5A(); return true;
    case 0x0D2FB8U: f_0D2FB8(); return true;
    case 0x0D31E8U: f_0D31E8(); return true;
    case 0x0D322EU: f_0D322E(); return true;
    case 0x0D32D4U: f_0D32D4(); return true;
    case 0x0D3306U: f_0D3306(); return true;
    case 0x0D3368U: f_0D3368(); return true;
    case 0x0D33E6U: f_0D33E6(); return true;
    case 0x0D345EU: f_0D345E(); return true;
    case 0x0D3576U: f_0D3576(); return true;
    case 0x0D35BCU: f_0D35BC(); return true;
    case 0x0D360CU: f_0D360C(); return true;
    case 0x0D3620U: f_0D3620(); return true;
    case 0x0D4486U: f_0D4486(); return true;
    case 0x0D4498U: f_0D4498(); return true;
    case 0x0D44A8U: f_0D44A8(); return true;
    case 0x0D44E4U: f_0D44E4(); return true;
    case 0x0D44FEU: f_0D44FE(); return true;
    case 0x0D4536U: f_0D4536(); return true;
    case 0x0D4552U: f_0D4552(); return true;
    case 0x0D4576U: f_0D4576(); return true;
    case 0x0D458CU: f_0D458C(); return true;
    case 0x0D45CAU: f_0D45CA(); return true;
    case 0x0D45E4U: f_0D45E4(); return true;
    case 0x0D4618U: f_0D4618(); return true;
    case 0x0D4634U: f_0D4634(); return true;
    case 0x0D4654U: f_0D4654(); return true;
    case 0x0D466EU: f_0D466E(); return true;
    case 0x0D46AAU: f_0D46AA(); return true;
    case 0x0D46C6U: f_0D46C6(); return true;
    case 0x0D46EEU: f_0D46EE(); return true;
    case 0x0D4710U: f_0D4710(); return true;
    case 0x0D473CU: f_0D473C(); return true;
    case 0x0D4750U: f_0D4750(); return true;
    case 0x0D4774U: f_0D4774(); return true;
    case 0x0D47ACU: f_0D47AC(); return true;
    case 0x0D47F4U: f_0D47F4(); return true;
    case 0x0D4818U: f_0D4818(); return true;
    case 0x0D483AU: f_0D483A(); return true;
    case 0x0D485CU: f_0D485C(); return true;
    case 0x0D4868U: f_0D4868(); return true;
    case 0x0D4894U: f_0D4894(); return true;
    case 0x0D48F2U: f_0D48F2(); return true;
    case 0x0D491EU: f_0D491E(); return true;
    case 0x0D4972U: f_0D4972(); return true;
    case 0x0D49D8U: f_0D49D8(); return true;
    case 0x0D4A12U: f_0D4A12(); return true;
    case 0x0D4A48U: f_0D4A48(); return true;
    case 0x0D4C62U: f_0D4C62(); return true;
    case 0x0D4C78U: f_0D4C78(); return true;
    case 0x0D5B3EU: f_0D5B3E(); return true;
    case 0x0D5B94U: f_0D5B94(); return true;
    case 0x0D5BA4U: f_0D5BA4(); return true;
    case 0x0D5BBAU: f_0D5BBA(); return true;
    case 0x0D5C44U: f_0D5C44(); return true;
    case 0x0D5C5AU: f_0D5C5A(); return true;
    case 0x0D5C84U: f_0D5C84(); return true;
    case 0x0D5C9AU: f_0D5C9A(); return true;
    case 0x0D5DF6U: f_0D5DF6(); return true;
    case 0x0D5E32U: f_0D5E32(); return true;
    case 0x0D5E72U: f_0D5E72(); return true;
    case 0x0D5EA2U: f_0D5EA2(); return true;
    case 0x0D5ED0U: f_0D5ED0(); return true;
    case 0x0D5F94U: f_0D5F94(); return true;
    case 0x0D603EU: f_0D603E(); return true;
    case 0x0D6068U: f_0D6068(); return true;
    case 0x0D606EU: f_0D606E(); return true;
    case 0x0D609EU: f_0D609E(); return true;
    case 0x0D651AU: f_0D651A(); return true;
    case 0x0D6536U: f_0D6536(); return true;
    case 0x0D653CU: f_0D653C(); return true;
    case 0x0D655AU: f_0D655A(); return true;
    case 0x0D658EU: f_0D658E(); return true;
    case 0x0D6592U: f_0D6592(); return true;
    case 0x0D65B0U: f_0D65B0(); return true;
    case 0x0D65DCU: f_0D65DC(); return true;
    case 0x0D6624U: f_0D6624(); return true;
    case 0x0D6678U: f_0D6678(); return true;
    case 0x0D670CU: f_0D670C(); return true;
    case 0x0D681CU: f_0D681C(); return true;
    case 0x0D682AU: f_0D682A(); return true;
    case 0x0D683CU: f_0D683C(); return true;
    case 0x0D6842U: f_0D6842(); return true;
    case 0x0D7004U: f_0D7004(); return true;
    case 0x0D705AU: f_0D705A(); return true;
    case 0x0D7088U: f_0D7088(); return true;
    case 0x0D713EU: f_0D713E(); return true;
    case 0x0D715CU: f_0D715C(); return true;
    case 0x0D7194U: f_0D7194(); return true;
    case 0x0D7240U: f_0D7240(); return true;
    case 0x0D7318U: f_0D7318(); return true;
    case 0x0D731EU: f_0D731E(); return true;
    case 0x0D7332U: f_0D7332(); return true;
    case 0x0D7346U: f_0D7346(); return true;
    case 0x0D736AU: f_0D736A(); return true;
    case 0x0D73D0U: f_0D73D0(); return true;
    case 0x0D742CU: f_0D742C(); return true;
    case 0x0D7444U: f_0D7444(); return true;
    case 0x0D7AA8U: f_0D7AA8(); return true;
    case 0x0D7ADAU: f_0D7ADA(); return true;
    case 0x2F22BEU: f_2F22BE(); return true;
    case 0x2F22ECU: f_2F22EC(); return true;
    case 0x2F23D8U: f_2F23D8(); return true;
    case 0x2F244AU: f_2F244A(); return true;
    default: return false;
    }
}

bool CampaignActor::run_animation_callback(u32 callback, [[maybe_unused]] u32 payload) {
    switch (callback) {
    case 0x00BF0AU: f_00BF0A(); return true;
    case 0x00BF12U: f_00BF12(); return true;
    case 0x00BF1AU: f_00BF1A(); return true;
    case 0x00BF22U: f_00BF22(); return true;
    case 0x00BF2AU: f_00BF2A(); return true;
    case 0x00CE28U: f_00CE28(); return true;
    case 0x00CE36U: f_00CE36(); return true;
    case 0x00D60AU: f_00D60A(); return true;
    case 0x014E40U: f_014E40(); return true;
    case 0x014E74U: f_014E74(); return true;
    case 0x014EA0U: f_014EA0(); return true;
    case 0x014F0EU: f_014F0E(); return true;
    case 0x017CFAU: f_017CFA(); return true;
    case 0x017D62U: f_017D62(); return true;
    case 0x017DD6U: f_017DD6(); return true;
    case 0x018004U: f_018004(); return true;
    case 0x018124U: f_018124(); return true;
    case 0x01812CU: f_01812C(); return true;
    case 0x0185D0U: f_0185D0(); return true;
    case 0x01870EU: f_01870E(); return true;
    case 0x018746U: f_018746(); return true;
    case 0x0189E4U: f_0189E4(); return true;
    case 0x0189FCU: f_0189FC(); return true;
    case 0x018A14U: f_018A14(); return true;
    case 0x018A2CU: f_018A2C(); return true;
    case 0x018A44U: f_018A44(); return true;
    case 0x018A5CU: f_018A5C(); return true;
    case 0x021D9CU: f_021D9C(); return true;
    case 0x022222U: f_022222(); return true;
    case 0x024A2CU: f_024A2C(); return true;
    case 0x024A34U: f_024A34(); return true;
    case 0x024A3CU: f_024A3C(); return true;
    case 0x024BBEU: f_024BBE(); return true;
    case 0x024C34U: f_024C34(); return true;
    case 0x024CD8U: f_024CD8(); return true;
    case 0x024CEAU: f_024CEA(); return true;
    case 0x024CFCU: f_024CFC(); return true;
    case 0x027306U: f_027306(); return true;
    case 0x027352U: f_027352(); return true;
    case 0x027376U: f_027376(); return true;
    case 0x0273CEU: f_0273CE(); return true;
    case 0x0273F8U: f_0273F8(); return true;
    case 0x02744EU: f_02744E(); return true;
    case 0x027500U: f_027500(); return true;
    case 0x027524U: f_027524(); return true;
    case 0x02752CU: f_02752C(); return true;
    case 0x029280U: f_029280(); return true;
    case 0x02942EU: f_02942E(); return true;
    case 0x029492U: f_029492(); return true;
    case 0x0294EAU: f_0294EA(); return true;
    case 0x029518U: f_029518(); return true;
    case 0x029528U: f_029528(); return true;
    case 0x029538U: f_029538(); return true;
    case 0x02B24EU: f_02B24E(); return true;
    case 0x02B29AU: f_02B29A(); return true;
    case 0x02B2CAU: f_02B2CA(); return true;
    case 0x02BD42U: f_02BD42(); return true;
    case 0x02BDA6U: f_02BDA6(); return true;
    case 0x02BDD2U: f_02BDD2(); return true;
    case 0x02BDF8U: f_02BDF8(); return true;
    case 0x02BE2AU: f_02BE2A(); return true;
    case 0x02BE4EU: f_02BE4E(); return true;
    case 0x02CDEAU: f_02CDEA(); return true;
    case 0x02CDF6U: f_02CDF6(); return true;
    case 0x02CED2U: f_02CED2(); return true;
    case 0x02E972U: f_02E972(); return true;
    case 0x02ED1AU: f_02ED1A(); return true;
    case 0x02ED42U: f_02ED42(); return true;
    case 0x02EDB6U: f_02EDB6(); return true;
    case 0x02EE2AU: f_02EE2A(); return true;
    case 0x02EEAAU: f_02EEAA(); return true;
    case 0x02EF2AU: f_02EF2A(); return true;
    case 0x02EF98U: f_02EF98(); return true;
    case 0x031A92U: f_031A92(); return true;
    case 0x031ABEU: f_031ABE(); return true;
    case 0x03517AU: f_03517A(); return true;
    case 0x0351B2U: f_0351B2(); return true;
    case 0x035202U: f_035202(); return true;
    case 0x03C1FAU: f_03C1FA(); return true;
    case 0x03C2C6U: f_03C2C6(); return true;
    case 0x03C314U: f_03C314(); return true;
    case 0x03F992U: f_03F992(); return true;
    case 0x03F9B2U: f_03F9B2(); return true;
    case 0x03F9D2U: f_03F9D2(); return true;
    case 0x03F9F2U: f_03F9F2(); return true;
    case 0x03FA12U: f_03FA12(); return true;
    case 0x03FA32U: f_03FA32(); return true;
    case 0x03FA52U: f_03FA52(); return true;
    case 0x03FA72U: f_03FA72(); return true;
    case 0x03FA92U: f_03FA92(); return true;
    case 0x03FAB2U: f_03FAB2(); return true;
    case 0x03FAD2U: f_03FAD2(); return true;
    case 0x03FB30U: f_03FB30(); return true;
    case 0x03FB8AU: f_03FB8A(); return true;
    case 0x03FBE4U: f_03FBE4(); return true;
    case 0x0428EAU: f_0428EA(); return true;
    case 0x042918U: f_042918(); return true;
    case 0x0448FEU: f_0448FE(); return true;
    case 0x044988U: f_044988(); return true;
    case 0x046662U: f_046662(); return true;
    case 0x0468C2U: f_0468C2(); return true;
    case 0x0468F4U: f_0468F4(); return true;
    case 0x046926U: f_046926(); return true;
    case 0x04694EU: f_04694E(); return true;
    case 0x04695AU: f_04695A(); return true;
    case 0x0469A8U: f_0469A8(); return true;
    case 0x0469B0U: f_0469B0(); return true;
    case 0x0469B8U: f_0469B8(); return true;
    case 0x0469CAU: f_0469CA(); return true;
    case 0x048B0CU: f_048B0C(); return true;
    case 0x048B18U: f_048B18(); return true;
    case 0x04930AU: f_04930A(); return true;
    case 0x04934AU: f_04934A(); return true;
    case 0x0493F0U: f_0493F0(); return true;
    case 0x04A614U: f_04A614(); return true;
    case 0x04D1C0U: f_04D1C0(payload); return true;
    case 0x055AA0U: f_055AA0(); return true;
    case 0x055AB2U: f_055AB2(); return true;
    case 0x055B0AU: f_055B0A(); return true;
    case 0x055B14U: f_055B14(); return true;
    case 0x0587B0U: f_0587B0(); return true;
    case 0x05A12EU: f_05A12E(); return true;
    case 0x05A1C2U: f_05A1C2(); return true;
    case 0x05A226U: f_05A226(); return true;
    case 0x05A29AU: f_05A29A(); return true;
    case 0x05ACA8U: f_05ACA8(); return true;
    case 0x05ACDCU: f_05ACDC(); return true;
    case 0x05ACE6U: f_05ACE6(); return true;
    case 0x05ACF2U: f_05ACF2(); return true;
    case 0x05AD1AU: f_05AD1A(); return true;
    case 0x05AD38U: f_05AD38(); return true;
    case 0x05AD42U: f_05AD42(); return true;
    case 0x05AD4CU: f_05AD4C(); return true;
    case 0x05AD5CU: f_05AD5C(); return true;
    case 0x05B166U: f_05B166(); return true;
    case 0x05B17EU: f_05B17E(); return true;
    case 0x05B196U: f_05B196(); return true;
    case 0x05B1E6U: f_05B1E6(); return true;
    case 0x05B1EEU: f_05B1EE(); return true;
    case 0x05B204U: f_05B204(); return true;
    case 0x05B9A4U: f_05B9A4(); return true;
    case 0x05B9B4U: f_05B9B4(); return true;
    case 0x05B9E2U: f_05B9E2(); return true;
    case 0x05BB9EU: f_05BB9E(); return true;
    case 0x05BBC6U: f_05BBC6(); return true;
    case 0x05BBD8U: f_05BBD8(); return true;
    case 0x05BBE0U: f_05BBE0(); return true;
    case 0x05BBFEU: f_05BBFE(); return true;
    case 0x05BC14U: f_05BC14(); return true;
    case 0x05BC22U: f_05BC22(); return true;
    case 0x05BC2CU: f_05BC2C(); return true;
    case 0x05D17CU: f_05D17C(); return true;
    case 0x0601F6U: f_0601F6(); return true;
    case 0x06033AU: f_06033A(); return true;
    case 0x06037EU: f_06037E(); return true;
    case 0x060396U: f_060396(); return true;
    case 0x060884U: f_060884(); return true;
    case 0x061028U: f_061028(); return true;
    case 0x0613F2U: f_0613F2(); return true;
    case 0x06162CU: f_06162C(); return true;
    case 0x061638U: f_061638(); return true;
    case 0x061AA6U: f_061AA6(); return true;
    case 0x061AC2U: f_061AC2(); return true;
    case 0x061D20U: f_061D20(); return true;
    case 0x061D30U: f_061D30(); return true;
    case 0x061D44U: f_061D44(); return true;
    case 0x061D4EU: f_061D4E(); return true;
    case 0x061FEEU: f_061FEE(); return true;
    case 0x062002U: f_062002(); return true;
    case 0x06202AU: f_06202A(); return true;
    case 0x06231EU: f_06231E(); return true;
    case 0x062412U: f_062412(); return true;
    case 0x062456U: f_062456(); return true;
    case 0x062654U: f_062654(); return true;
    case 0x0628B6U: f_0628B6(); return true;
    case 0x0628D6U: f_0628D6(); return true;
    case 0x062D90U: f_062D90(); return true;
    case 0x062DA6U: f_062DA6(); return true;
    case 0x062DBAU: f_062DBA(); return true;
    case 0x062DD8U: f_062DD8(); return true;
    case 0x062DF0U: f_062DF0(); return true;
    case 0x062E0AU: f_062E0A(); return true;
    case 0x062E1AU: f_062E1A(); return true;
    case 0x062E2AU: f_062E2A(); return true;
    case 0x062E40U: f_062E40(); return true;
    case 0x062E4EU: f_062E4E(); return true;
    case 0x062E5CU: f_062E5C(); return true;
    case 0x062E6AU: f_062E6A(); return true;
    case 0x062E8EU: f_062E8E(); return true;
    case 0x062E9CU: f_062E9C(); return true;
    case 0x062EAAU: f_062EAA(); return true;
    case 0x062EB8U: f_062EB8(); return true;
    case 0x062EDCU: f_062EDC(); return true;
    case 0x062EEAU: f_062EEA(); return true;
    case 0x062EF8U: f_062EF8(); return true;
    case 0x062F06U: f_062F06(); return true;
    case 0x06319CU: f_06319C(); return true;
    case 0x0631C2U: f_0631C2(); return true;
    case 0x0631EEU: f_0631EE(); return true;
    case 0x06358CU: f_06358C(); return true;
    case 0x0635AEU: f_0635AE(); return true;
    case 0x0642FCU: f_0642FC(); return true;
    case 0x06461AU: f_06461A(); return true;
    case 0x064A70U: f_064A70(); return true;
    case 0x065376U: f_065376(); return true;
    case 0x0654DAU: f_0654DA(); return true;
    case 0x06563CU: f_06563C(); return true;
    case 0x0656A4U: f_0656A4(); return true;
    case 0x066406U: f_066406(); return true;
    case 0x066508U: f_066508(); return true;
    case 0x0665D2U: f_0665D2(); return true;
    case 0x06669CU: f_06669C(); return true;
    case 0x066766U: f_066766(); return true;
    case 0x066830U: f_066830(); return true;
    case 0x0668FAU: f_0668FA(); return true;
    case 0x0669C4U: f_0669C4(); return true;
    case 0x067FCCU: f_067FCC(); return true;
    case 0x0688B6U: f_0688B6(); return true;
    case 0x06B53EU: f_06B53E(); return true;
    case 0x06B548U: f_06B548(); return true;
    case 0x06B572U: f_06B572(); return true;
    case 0x06E06EU: f_06E06E(); return true;
    case 0x06E1E2U: f_06E1E2(); return true;
    case 0x070CF6U: f_070CF6(); return true;
    case 0x0719E4U: f_0719E4(); return true;
    case 0x074BC2U: f_074BC2(); return true;
    case 0x074BCAU: f_074BCA(); return true;
    case 0x074BD8U: f_074BD8(); return true;
    case 0x075DA0U: f_075DA0(); return true;
    case 0x075DCEU: f_075DCE(); return true;
    case 0x075DFCU: f_075DFC(); return true;
    case 0x076018U: f_076018(); return true;
    case 0x0765ACU: f_0765AC(); return true;
    case 0x076846U: f_076846(); return true;
    case 0x08091CU: front_layer(); return true;
    case 0x08093EU: back_layer(); return true;
    case 0x08794CU: f_08794C(payload); return true;
    case 0x08795EU: f_08795E(payload); return true;
    case 0x08A20CU: f_08A20C(); return true;
    case 0x08B6F4U: f_08B6F4(); return true;
    case 0x08B70AU: f_08B70A(); return true;
    case 0x08B720U: f_08B720(); return true;
    case 0x08B736U: f_08B736(); return true;
    case 0x08B74CU: f_08B74C(); return true;
    case 0x08B762U: f_08B762(); return true;
    case 0x08BA20U: f_08BA20(payload); return true;
    case 0x08BA2EU: f_08BA2E(); return true;
    case 0x08BA36U: f_08BA36(payload); return true;
    case 0x08BF20U: f_08BF20(); return true;
    case 0x08CBCAU: f_08CBCA(); return true;
    case 0x0958DAU: f_0958DA(payload); return true;
    case 0x095954U: f_095954(); return true;
    case 0x09595CU: f_09595C(); return true;
    case 0x095968U: f_095968(); return true;
    case 0x095970U: f_095970(); return true;
    case 0x095978U: f_095978(); return true;
    case 0x095980U: f_095980(); return true;
    case 0x095988U: f_095988(); return true;
    case 0x095990U: f_095990(); return true;
    case 0x095998U: f_095998(); return true;
    case 0x0959A0U: f_0959A0(); return true;
    case 0x0959A8U: f_0959A8(); return true;
    case 0x0959B0U: f_0959B0(); return true;
    case 0x0959B8U: f_0959B8(); return true;
    case 0x0959C0U: f_0959C0(); return true;
    case 0x0959C8U: f_0959C8(); return true;
    case 0x0959D0U: f_0959D0(); return true;
    case 0x0959D8U: f_0959D8(); return true;
    case 0x0959E0U: f_0959E0(); return true;
    case 0x0959E8U: f_0959E8(); return true;
    case 0x0959F0U: f_0959F0(); return true;
    case 0x095B1AU: f_095B1A(payload); return true;
    case 0x095BB0U: f_095BB0(); return true;
    case 0x095CF2U: f_095CF2(); return true;
    case 0x095DB2U: f_095DB2(); return true;
    case 0x095E02U: f_095E02(); return true;
    case 0x095E2EU: f_095E2E(); return true;
    case 0x095E5AU: f_095E5A(); return true;
    case 0x095FCEU: f_095FCE(); return true;
    case 0x098956U: free_terrain_slot(); return true;
    case 0x09B92EU: f_09B92E(); return true;
    case 0x0A145EU: f_0A145E(); return true;
    case 0x0A14AAU: f_0A14AA(); return true;
    case 0x0A14B2U: f_0A14B2(); return true;
    case 0x0A14C2U: f_0A14C2(); return true;
    case 0x0A14D2U: f_0A14D2(); return true;
    case 0x0A14E2U: f_0A14E2(); return true;
    case 0x0A14F2U: f_0A14F2(); return true;
    case 0x0A1502U: f_0A1502(); return true;
    case 0x0A1512U: f_0A1512(); return true;
    case 0x0A1522U: f_0A1522(); return true;
    case 0x0A1532U: f_0A1532(); return true;
    case 0x0A1542U: f_0A1542(); return true;
    case 0x0A1552U: f_0A1552(); return true;
    case 0x0A1562U: f_0A1562(); return true;
    case 0x0A1572U: f_0A1572(); return true;
    case 0x0A1582U: f_0A1582(); return true;
    case 0x0A1592U: f_0A1592(kFromElsewhere); return true;
    case 0x0A159CU: f_0A159C(kFromElsewhere); return true;
    case 0x0A15DAU: f_0A15DA(); return true;
    case 0x0A15EEU: f_0A15EE(); return true;
    case 0x0A15F6U: f_0A15F6(); return true;
    case 0x0A1600U: f_0A1600(); return true;
    case 0x0A160CU: f_0A160C(); return true;
    case 0x0A1618U: f_0A1618(payload); return true;
    case 0x0A161EU: f_0A161E(kFromElsewhere, payload); return true;
    case 0x0A1640U: f_0A1640(kFromElsewhere, payload); return true;
    case 0x0A1664U: f_0A1664(); return true;
    case 0x0A1676U: f_0A1676(); return true;
    case 0x0A5898U: f_0A5898(); return true;
    case 0x0A61D4U: f_0A61D4(); return true;
    case 0x0A6324U: f_0A6324(); return true;
    case 0x0A635AU: f_0A635A(); return true;
    case 0x0A63C8U: f_0A63C8(payload); return true;
    case 0x0A9B74U: f_0A9B74(); return true;
    case 0x0A9D6CU: f_0A9D6C(); return true;
    case 0x0AABD2U: f_0AABD2(); return true;
    case 0x0AABF4U: f_0AABF4(); return true;
    case 0x0AAC06U: f_0AAC06(); return true;
    case 0x0AE27AU: f_0AE27A(); return true;
    case 0x0AE2D4U: f_0AE2D4(); return true;
    case 0x0AE32EU: f_0AE32E(); return true;
    case 0x0B14F6U: f_0B14F6(); return true;
    case 0x0B1516U: f_0B1516(); return true;
    case 0x0B1536U: f_0B1536(); return true;
    case 0x0B260EU: f_0B260E(); return true;
    case 0x0B2622U: f_0B2622(); return true;
    case 0x0B274CU: f_0B274C(); return true;
    case 0x0B2758U: f_0B2758(); return true;
    case 0x0B2764U: f_0B2764(); return true;
    case 0x0B278EU: f_0B278E(); return true;
    case 0x0B2966U: f_0B2966(); return true;
    case 0x0B2982U: f_0B2982(); return true;
    case 0x0B6754U: f_0B6754(); return true;
    case 0x0B6794U: f_0B6794(); return true;
    case 0x0B679CU: f_0B679C(); return true;
    case 0x0B6954U: f_0B6954(); return true;
    case 0x0B6D3AU: f_0B6D3A(); return true;
    case 0x0B6D5EU: f_0B6D5E(); return true;
    case 0x0B8FECU: f_0B8FEC(); return true;
    case 0x0BB376U: f_0BB376(); return true;
    case 0x0BB390U: f_0BB390(); return true;
    case 0x0BBB28U: f_0BBB28(); return true;
    case 0x0BBC08U: f_0BBC08(); return true;
    case 0x0BBC5CU: f_0BBC5C(); return true;
    case 0x0BC788U: f_0BC788(); return true;
    case 0x0BC7D8U: f_0BC7D8(); return true;
    case 0x0BC82AU: f_0BC82A(); return true;
    case 0x0BCDFAU: f_0BCDFA(); return true;
    case 0x0BCEEEU: f_0BCEEE(); return true;
    case 0x0BD048U: f_0BD048(); return true;
    case 0x0BD14AU: f_0BD14A(); return true;
    case 0x0BD646U: f_0BD646(); return true;
    case 0x0BD662U: f_0BD662(); return true;
    case 0x0BD684U: f_0BD684(); return true;
    case 0x0BD776U: f_0BD776(); return true;
    case 0x0BD868U: f_0BD868(); return true;
    case 0x0BD95AU: f_0BD95A(); return true;
    case 0x0BD972U: f_0BD972(); return true;
    case 0x0BDA58U: f_0BDA58(); return true;
    case 0x0BDC4AU: f_0BDC4A(); return true;
    case 0x0BF454U: f_0BF454(); return true;
    case 0x0BF5D8U: f_0BF5D8(); return true;
    case 0x0BF5EAU: f_0BF5EA(); return true;
    case 0x0BF5FCU: f_0BF5FC(); return true;
    case 0x0BF638U: f_0BF638(); return true;
    case 0x0C02E0U: f_0C02E0(); return true;
    case 0x0C0344U: f_0C0344(); return true;
    case 0x0C1E06U: f_0C1E06(); return true;
    case 0x0C1E2AU: f_0C1E2A(); return true;
    case 0x0C1E74U: f_0C1E74(); return true;
    case 0x0C1EEAU: f_0C1EEA(); return true;
    case 0x0C1EF6U: f_0C1EF6(); return true;
    case 0x0C24D6U: f_0C24D6(); return true;
    case 0x0C24DEU: f_0C24DE(); return true;
    case 0x0C24FAU: f_0C24FA(); return true;
    case 0x0C2510U: f_0C2510(); return true;
    case 0x0C2518U: f_0C2518(); return true;
    case 0x0C2520U: f_0C2520(); return true;
    case 0x0C252AU: f_0C252A(); return true;
    case 0x0C2536U: f_0C2536(); return true;
    case 0x0C2548U: f_0C2548(); return true;
    case 0x0C440CU: f_0C440C(); return true;
    case 0x0CE1A0U: f_0CE1A0(); return true;
    case 0x0D01D6U: f_0D01D6(); return true;
    case 0x0D2EB0U: f_0D2EB0(); return true;
    case 0x0D3C96U: f_0D3C96(); return true;
    case 0x0D5080U: f_0D5080(payload); return true;
    case 0x0D5088U: f_0D5088(); return true;
    case 0x0D50B4U: f_0D50B4(); return true;
    case 0x0D50BCU: f_0D50BC(); return true;
    case 0x0D50C4U: f_0D50C4(payload); return true;
    case 0x0D50DAU: f_0D50DA(); return true;
    case 0x0D50FCU: f_0D50FC(); return true;
    case 0x0D5D2AU: f_0D5D2A(); return true;
    case 0x2E7A56U: f_2E7A56(); return true;
    case 0x2F22A8U: f_2F22A8(); return true;
    case 0x2F23A6U: f_2F23A6(payload); return true;
    default: return false;
    }
}

bool CampaignActor::run_stage_hook(u32 target) {
    switch (target) {
    case 0x0537D6U: f_0537D6(); return true;
    case 0x056602U: f_056602(); return true;
    case 0x056BF6U: f_056BF6(); return true;
    case 0x056D60U: f_056D60(); return true;
    case 0x056D68U: f_056D68(); return true;
    case 0x0572E6U: f_0572E6(); return true;
    case 0x0572FEU: f_0572FE(); return true;
    case 0x0573A0U: f_0573A0(); return true;
    case 0x0573D0U: f_0573D0(); return true;
    case 0x0575BEU: f_0575BE(); return true;
    case 0x0576FAU: f_0576FA(); return true;
    case 0x057772U: f_057772(); return true;
    case 0x057BBCU: f_057BBC(); return true;
    case 0x05801EU: f_05801E(); return true;
    case 0x058B32U: f_058B32(); return true;
    case 0x058D30U: f_058D30(); return true;
    case 0x0C886CU: f_0C886C(); return true;
    case 0x0C8876U: f_0C8876(); return true;
    case 0x0C8880U: f_0C8880(); return true;
    case 0x0C888CU: f_0C888C(); return true;
    case 0x0C8898U: f_0C8898(); return true;
    case 0x0C8A02U: f_0C8A02(); return true;
    case 0x0C8A08U: f_0C8A08(); return true;
    case 0x0C8A18U: f_0C8A18(); return true;
    case 0x0C8A20U: f_0C8A20(); return true;
    case 0x0C8A28U: f_0C8A28(); return true;
    case 0x0C8A40U: f_0C8A40(); return true;
    case 0x0C8A4CU: f_0C8A4C(); return true;
    case 0x0C8A64U: f_0C8A64(); return true;
    case 0x0C8D28U: f_0C8D28(); return true;
    case 0x0C8D4AU: f_0C8D4A(); return true;
    case 0x0C8D6CU: f_0C8D6C(); return true;
    case 0x0C8D8EU: f_0C8D8E(); return true;
    case 0x0C8DB0U: f_0C8DB0(); return true;
    case 0x0C8E4CU: f_0C8E4C(); return true;
    case 0x0C9D1CU: f_0C9D1C(); return true;
    case 0x0C9D4CU: f_0C9D4C(); return true;
    case 0x0C9D7CU: f_0C9D7C(); return true;
    case 0x0C9DACU: f_0C9DAC(); return true;
    case 0x0C9DB2U: f_0C9DB2(); return true;
    case 0x0C9DB8U: f_0C9DB8(); return true;
    case 0x0C9DBEU: f_0C9DBE(); return true;
    case 0x0C9DC4U: f_0C9DC4(); return true;
    case 0x0C9DCAU: f_0C9DCA(); return true;
    case 0x0C9DD0U: f_0C9DD0(); return true;
    case 0x0C9DD6U: f_0C9DD6(); return true;
    case 0x0C9DDCU: f_0C9DDC(); return true;
    case 0x0C9DE2U: f_0C9DE2(); return true;
    case 0x0C9DE8U: f_0C9DE8(); return true;
    case 0x0C9DEEU: f_0C9DEE(); return true;
    case 0x0C9DF4U: f_0C9DF4(); return true;
    case 0x0C9DFAU: f_0C9DFA(); return true;
    case 0x0C9E00U: f_0C9E00(); return true;
    case 0x0C9E06U: f_0C9E06(); return true;
    case 0x0C9E0CU: f_0C9E0C(); return true;
    case 0x0C9E12U: f_0C9E12(); return true;
    case 0x0C9E18U: f_0C9E18(); return true;
    case 0x0C9E1EU: f_0C9E1E(); return true;
    case 0x0C9E24U: f_0C9E24(); return true;
    case 0x0C9E2AU: f_0C9E2A(); return true;
    case 0x0C9E98U: f_0C9E98(); return true;
    case 0x0C9EEAU: f_0C9EEA(); return true;
    case 0x0C9EF0U: f_0C9EF0(); return true;
    case 0x0C9EF6U: f_0C9EF6(); return true;
    case 0x0C9EFCU: f_0C9EFC(); return true;
    case 0x0C9F02U: f_0C9F02(); return true;
    case 0x0C9F08U: f_0C9F08(); return true;
    case 0x0C9F0EU: f_0C9F0E(); return true;
    case 0x0C9F14U: f_0C9F14(); return true;
    case 0x0C9F1AU: f_0C9F1A(); return true;
    case 0x0C9F20U: f_0C9F20(); return true;
    case 0x0C9F26U: f_0C9F26(); return true;
    case 0x0C9F2CU: f_0C9F2C(); return true;
    case 0x0C9F32U: f_0C9F32(); return true;
    case 0x0C9F38U: f_0C9F38(); return true;
    case 0x0C9F3EU: f_0C9F3E(); return true;
    case 0x0C9F44U: f_0C9F44(); return true;
    case 0x0C9F4AU: f_0C9F4A(); return true;
    case 0x0C9F50U: f_0C9F50(); return true;
    case 0x0C9F56U: f_0C9F56(); return true;
    case 0x0C9F5CU: f_0C9F5C(); return true;
    case 0x0C9F62U: f_0C9F62(); return true;
    case 0x0C9F68U: f_0C9F68(); return true;
    case 0x0C9F6EU: f_0C9F6E(); return true;
    case 0x0C9F74U: f_0C9F74(); return true;
    case 0x0C9F7AU: f_0C9F7A(); return true;
    case 0x0C9F80U: f_0C9F80(); return true;
    case 0x0C9F86U: f_0C9F86(); return true;
    case 0x0C9F8CU: f_0C9F8C(); return true;
    case 0x0C9F92U: f_0C9F92(); return true;
    case 0x0C9F98U: f_0C9F98(); return true;
    case 0x0C9F9EU: f_0C9F9E(); return true;
    case 0x0C9FA4U: f_0C9FA4(); return true;
    case 0x0CA5AEU: f_0CA5AE(); return true;
    default: return false;
    }
}

}  // namespace mslug2::recomp
