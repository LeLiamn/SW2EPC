/*
 * sw2e_protos.h - prototypes of the functions defined in src/, written by tools/make_protos.py
 * from their definitions (do not edit by hand). Types local to a file appear as void *.
 * A file defines SW2E_FILE_<NAME>_C before including it, which leaves out its own functions.
 * Where the original callers of a file see a function differently from its definition (they do
 * not mask a byte result, say), the file defines SW2E_OWN_PROTO_func_<ADDR> and declares it
 * itself, on the PS2 build only.
 */
#ifndef SW2E_PROTOS_H
#define SW2E_PROTOS_H

/* uses only basic C types, plus ps2ptr (sw2e_mem.h) */

#ifndef SW2E_FILE_ACTION_CHOICE_C
int func_00241250(unsigned char *, int *, int);
void func_00243F10(unsigned char *, int);
void func_00244260(unsigned char *, int);
void func_00244D20(unsigned char *, unsigned char *);
void func_00245ED0(int, unsigned char *);
void func_002468A0(unsigned char *);
#endif

#ifndef SW2E_FILE_ACTOR_STATUS_C
void func_0024FA00(void);
unsigned int func_0024FA80(unsigned int);
int func_0024FB50(unsigned char *, unsigned int *);
void func_0024FCB0(unsigned char *, unsigned int *);
int func_0024FEE0(unsigned char *, unsigned int *, int);
void func_0024FF00(unsigned char *, unsigned int *);
int func_0024FF60(unsigned char *, unsigned int *, int);
void func_00250120(unsigned char *, unsigned int *, int);
void func_00250190(unsigned char *, unsigned int *, int);
int func_00250310(unsigned char *, unsigned int *);
void func_00250330(unsigned char *, unsigned int *);
int func_00250350(unsigned char *, unsigned int *);
void func_00250410(unsigned char *, unsigned int *);
int func_00250470(unsigned char *, unsigned int *);
void func_00250490(unsigned char *, unsigned int *);
int func_002504B0(unsigned char *, unsigned int *);
void func_00250570(unsigned char *, unsigned int *);
int func_002505E0(unsigned char *, unsigned int *, int);
void func_00250730(unsigned char *, unsigned int *);
int func_00250870(unsigned char *, unsigned int *);
void func_00250A60(unsigned char *, unsigned int *);
int func_00250BD0(unsigned char *, unsigned int *);
void func_00250BF0(unsigned char *, unsigned int *);
int func_00250C10(unsigned char *, unsigned int *);
void func_00250D00(unsigned char *, unsigned int *);
int func_00250DC0(unsigned char *, unsigned int *);
void func_00250DE0(unsigned char *, unsigned int *);
int func_00250E30(unsigned char *, unsigned int *);
void func_00251000(unsigned char *, unsigned int *);
int func_00251370(unsigned char *, unsigned int *);
void func_00251390(unsigned char *, unsigned int *);
int func_002513D0(unsigned char *, unsigned int *);
void func_00251470(unsigned char *, unsigned int *);
void func_002514E0(unsigned char *, unsigned int *);
int func_00251550(unsigned char *, unsigned int *, int, int);
void func_00251570(unsigned char *, unsigned int *);
int func_00251590(unsigned char *, unsigned int *, int, int);
void func_00251680(unsigned char *, unsigned int *);
int func_00251730(unsigned char *, unsigned int *, int);
void func_00251860(unsigned char *, unsigned int *);
int func_002519A0(unsigned char *, unsigned int *, int);
void func_002519C0(unsigned char *, unsigned int *);
int func_00251A00(unsigned char *, unsigned int *, int);
void func_00251AB0(unsigned char *, unsigned int *);
void func_00251B20(unsigned char *, unsigned int *);
int func_00251C20(unsigned char *, unsigned int *, int);
void func_00251C40(unsigned char *, unsigned int *);
int func_00251C80(unsigned char *, unsigned int *, int);
void func_00251D90(unsigned char *, unsigned int *);
void func_00251E00(unsigned char *, unsigned int *);
int func_002520A0(unsigned char *, unsigned int *);
void func_002520C0(unsigned char *, unsigned int *);
int func_002520E0(unsigned char *, unsigned int *);
void func_00252190(unsigned char *, unsigned int *);
int func_00252250(unsigned char *, unsigned int *);
void func_00252270(unsigned char *, unsigned int *);
int func_00252290(unsigned char *, unsigned int *);
void func_00252340(unsigned char *, unsigned int *);
int func_00252400(unsigned char *);
void func_002524B0(unsigned char *, unsigned int *);
int func_002525A0(unsigned char *, unsigned int *, int);
void func_002525C0(unsigned char *, unsigned int *);
int func_00252600(unsigned char *, unsigned int *, int);
void func_002526C0(unsigned char *, unsigned int *);
void func_00252740(unsigned char *, unsigned int *);
int func_002527B0(unsigned char *, unsigned int *);
void func_002527D0(unsigned char *, unsigned int *);
int func_00252810(unsigned char *, unsigned int *);
void func_002528D0(unsigned char *, unsigned int *);
void func_00252940(unsigned char *, unsigned int *);
void func_00252A10(unsigned int *, unsigned char *);
void func_00252CF0(unsigned int *, unsigned char *);
void func_00252F00(unsigned int *, unsigned char *);
void func_002530A0(unsigned int *, unsigned char *);
void func_00253250(void);
void func_00253300(unsigned int, unsigned char *);
void func_00253480(void);
void func_00253690(unsigned int, unsigned char *);
void func_00253790(unsigned char *);
void func_00253800(unsigned char *);
void func_002538C0(unsigned int, unsigned char);
void func_002539F0(unsigned char *);
void func_00253A60(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_00253B50
void func_00253B50(unsigned char *, unsigned int);
#endif
void func_00253C70(unsigned char *);
void func_00253CB0(unsigned char *, unsigned char);
void func_00253D20(unsigned char *);
unsigned char *func_00253E40(unsigned char *, unsigned char, unsigned char);
void func_00253EA0(unsigned int, unsigned char);
void func_00253F30(unsigned char *);
void func_00253FC0(void);
void func_00254030(void);
#endif

#ifndef SW2E_FILE_BATTLE_FLOW_C
void func_00180880(unsigned char *);
void func_00180E90(unsigned char *);
void func_00180EC0(unsigned char *, int);
void func_00182340(void);
void func_00182350(void);
void func_001827F0(void);
unsigned char *func_001828C0(void);
void func_00182960(unsigned char *);
unsigned char *func_00182B40(unsigned char *);
void func_00182C20(void);
void func_00182E30(void);
void func_00182E70(void);
int func_00182F00(unsigned char *);
void func_00182F50(unsigned char *);
void func_00183010(unsigned char *, int);
void func_00183050(int);
void func_001833C0(int);
void func_001835E0(void);
void func_001835F0(void);
void func_00183600(void);
int func_001839B0(int);
int func_001839D0(void);
void func_00183A40(int);
void func_00183DE0(void);
void func_00183E70(unsigned char *);
void func_00183F00(unsigned char *);
void func_00184270(void);
void func_00184300(int);
void func_00184980(void);
void func_00185160(void);
void func_00185300(void);
#endif

#ifndef SW2E_FILE_BATTLE_FORMATION_C
void func_003F6BA0(unsigned int, unsigned int);
unsigned int func_003F6BE0(unsigned int);
unsigned int func_003F6C10(unsigned int);
void func_003F6C40(unsigned int, unsigned int, int);
unsigned int func_003F6CA0(unsigned int, unsigned int);
void func_003F6CF0(unsigned int, unsigned int, int);
int func_003F6D70(unsigned int, unsigned int);
void func_003F6DC0(unsigned int, int);
void func_003F6DF0(unsigned int, int);
unsigned int func_003F6E60(unsigned int);
void func_003F6E90(unsigned int, unsigned int, int);
int func_003F6F20(unsigned int, unsigned int);
void func_003F6F70(unsigned int, unsigned int);
unsigned int func_003F6FC0(unsigned int);
void func_003F6FF0(unsigned int);
void func_003F7030(unsigned char *);
void func_003F7060(void);
int func_003F7090(unsigned int, unsigned int);
int func_003F7110(unsigned int);
int func_003F71B0(unsigned int);
int func_003F71D0(unsigned int);
int func_003F7270(unsigned int);
int func_003F7310(int);
int func_003F73E0(int);
void func_003F7490(unsigned int, unsigned int, int);
void func_003F74E0(unsigned int, unsigned int);
void func_003F75F0(unsigned int);
void func_003F7640(void);
int func_003F7750(unsigned int);
#ifndef SW2E_OWN_PROTO_func_003F7780
int func_003F7780(unsigned int, unsigned int);
#endif
int func_003F77F0(unsigned int, unsigned int);
int func_003F78A0(unsigned int, unsigned int);
void func_003F7920(unsigned int, unsigned int, int);
void func_003F79B0(unsigned int);
void func_003F7A00(unsigned int);
unsigned int func_003F7A50(unsigned int);
unsigned int func_003F7AE0(unsigned int);
int func_003F7B70(unsigned int);
int func_003F7C00(unsigned int);
void func_003F7C60(unsigned int, unsigned int);
void func_003F7CF0(int, int);
void func_003F7D00(int);
void func_003F7D20(int);
void func_003F7D40(void);
void func_003F7E00(void);
void func_003F7E20(void);
unsigned int func_003F7E60(unsigned int, unsigned int, int);
void func_003F8000(void);
void func_003F8100(void);
void func_003F81D0(void);
void func_003F8260(void);
void func_003F8370(void);
void func_003F83D0(void);
void func_003F8480(void);
#endif

#ifndef SW2E_FILE_BATTLE_HUD_C
void func_002EBAA0(float, unsigned char *, const void *, unsigned int);
void func_002EBD80(float, unsigned char *, const void *);
void func_002EBE40(void);
void func_002EC0A0(void);
void func_002EC0C0(unsigned char *, int);
void func_003DE720(int);
void func_003DE8C0(int);
void func_003DEB30(void);
void func_003DEB40(int);
void func_003DEC40(void);
void func_003DEC60(void);
void func_003DEC80(void);
void func_003DECA0(void);
void func_003DECF0(void);
void func_003DED00(void);
void func_003DED10(int);
void func_003DEE10(void);
void func_003DEE30(void);
void func_003DEE50(void);
void func_003DEE70(void);
void func_003DEEC0(void);
void func_003DEED0(void);
void func_003DEEE0(int, int);
void func_003DEF30(void);
void func_003DEF50(void);
void func_003DEF70(void);
void func_003DEF90(void);
void func_003DEFB0(void);
void func_003DF020(void);
void func_003DF030(void);
void func_003DF040(int, int, int);
void func_003DF070(void);
void func_003DF0C0(void);
void func_003DF110(void);
void func_003DF160(void);
void func_003DF1B0(void);
void func_003DF1C0(void);
void func_003DF1D0(int, int);
void func_003DF220(void);
void func_003DF240(void);
void func_003DF260(void);
void func_003DF280(void);
void func_003DF2D0(void);
void func_003DF2E0(void);
void func_003DF2F0(int);
void func_003DF380(void);
void func_003DF3A0(void);
void func_003DF3C0(void);
void func_003DF3E0(void);
void func_003DF430(void);
void func_003DF490(void);
void func_003DF4F0(void);
void func_003DF560(void);
void func_003DF580(void);
void func_003E0A50(void);
void func_003E1260(void);
int func_003E1790(void);
#ifndef SW2E_OWN_PROTO_func_003E17B0
short func_003E17B0(void);
#endif
void func_003E17C0(void);
int func_003E1800(unsigned char *);
void func_003E1880(unsigned char *);
void func_003E18F0(int);
void func_003E1DD0(void);
int func_003E1F60(int, int);
int func_003E1F80(int);
int func_003E2000(int);
int func_003E2020(unsigned char *, unsigned char *);
int func_003E2130(unsigned char *, unsigned char *);
int func_003E2200(int);
int func_003E2330(int);
int func_003E2390(unsigned char *);
int func_003E23C0(int);
unsigned int func_003E23E0(unsigned char *);
unsigned int func_003E2510(unsigned char *);
unsigned char func_003E2640(unsigned char *);
void func_003E2770(void);
void func_003E27A0(int, int);
void func_003E2870(int);
void func_003E2B30(int);
void func_003E2D30(int);
int func_003E2D90(int, int);
int func_003E2DC0(int);
int func_003E2E00(int);
int func_003E2E80(int);
unsigned int func_003E2EF0(int);
float func_003E2F10(int);
int func_003E2F70(int);
int func_003E2FE0(int);
void func_003E3050(unsigned char *);
void func_003E30D0(void);
void func_003E3100(void);
void func_003E3150(void);
void func_003E3180(int, int, int, int, int, int);
void func_003E31D0(int, int, int, int, int, int);
void func_003E3220(int, int, int, int, int, int);
void func_003E3270(int, int, int, int, int, unsigned int);
#ifndef SW2E_OWN_PROTO_func_003E3470
void func_003E3470(int, int, int, int, int, int, int, int, int, int);
#endif
void func_003E3990(unsigned char *, int, int, int, int);
void func_003E3CE0(int, int, int, int, int, int);
void func_003E3D70(void);
void func_003E3DB0(int, int, int, int);
void func_003E3DF0(int, int, int, int);
void func_003E3E30(int, int, int, int, int);
void func_003E3E80(int, int, int, int, int);
void func_003E4140(int, int, int, int);
void func_003E41A0(int, int, int, int, int);
void func_003E4220(int, int, int, int);
void func_003E4280(void);
void func_003E42D0(void);
void func_003E4300(int, int, int, int, int);
void func_003E43C0(int, int, int, int, int);
void func_003E4480(void);
void func_003E44D0(void);
void func_003E4500(int, int, int, int);
void func_003E4540(int, int, int, int, int);
void func_003E4610(int, int, int, int, int);
int func_003E46B0(void);
unsigned char *func_003E46F0(void);
void func_003E4700(void);
void func_003E4740(unsigned char *);
int func_003E4780(int);
void func_003E47D0(int, int, int, int);
void func_003E48A0(void);
void func_003E4B30(void);
void func_003E4CD0(void);
void func_003E4D80(void);
void func_003E4DA0(void);
void func_003E5570(void);
void func_003E55F0(void);
void func_003E5610(void);
void func_003E5690(void);
void func_003E57D0(void);
int func_003E5830(void);
int func_003E58C0(void);
int func_003E5930(void);
void func_003E5970(void);
void func_003E5D20(void);
void func_003E5D80(void);
void func_003E5DE0(void);
void func_003E5E00(void);
void func_003E5ED0(void);
void func_003E63B0(void);
void func_003E68A0(void);
void func_003E68D0(void);
int func_003E6940(void);
int func_003E6BB0(void);
void func_003E6C10(void);
void func_003E6C60(void);
void func_003E6CA0(void);
int func_003E6CD0(void);
int func_003E6D30(void);
int func_003E6D90(void);
float func_003E6DF0(unsigned char *);
float func_003E6EC0(unsigned char *);
int func_003E6F90(unsigned char *);
float func_003E7050(void);
void func_003E7150(void);
void func_003E7260(void);
void func_003E7310(int);
void func_003E7430(void);
void func_003E7470(int);
#endif

#ifndef SW2E_FILE_BATTLE_LOADS_C
void func_0022DEC0(unsigned int, int);
void func_0022E020(unsigned int);
void func_0022E090(float *, float *);
void func_0022E150(void);
void func_0022E280(void);
void func_0022E5D0(void);
void func_0022EF00(void);
#endif

#ifndef SW2E_FILE_BATTLE_MENU_DRAW_C
int func_0027FD20(int, int);
int func_0027FD90(int);
int func_0027FE00(unsigned int);
void func_0027FE60(int);
void func_00280F30(void);
void func_00281090(const void *, unsigned char, unsigned char, int);
void func_002815D0(const void *, unsigned char, const unsigned char *, int, const int *);
int func_00281C40(int);
int func_00281CD0(int);
void func_00281D20(int, int);
void func_00282020(unsigned char *, unsigned char *, unsigned char *, int *);
void func_002821F0(int, int, int, int, int, int, int);
void func_00282A80(int);
void func_00282B00(int, int, int, int, unsigned char, int);
void func_00283280(int, int, int, int, unsigned char, int);
#ifndef SW2E_OWN_PROTO_func_00283600
void func_00283600(int, unsigned char);
#endif
void func_00283CC0(int);
void func_00283F70(unsigned char *, unsigned char *, int);
void func_00283FA0(int, unsigned char *, unsigned char *);
void func_00283FD0(int, int, int, int, int, int, int, unsigned char **, int, unsigned char, int, int);
void func_00284950(unsigned char **);
void func_00284A10(unsigned char);
void func_00284A80(int, int, int, int, int);
void func_00284B60(int, unsigned char *, unsigned char *);
void func_00284C40(int, int, int, int, int);
void func_00284D40(int, unsigned char *, unsigned char *);
void func_00284EF0(void);
void func_00284F00(int, unsigned char);
void func_00285000(int);
void func_00285010(void);
void func_00285020(int, int, int, int, unsigned char, int, int);
void func_00285590(void);
void func_00285610(unsigned char);
void func_00285680(void);
void func_002856A0(void);
#endif

#ifndef SW2E_FILE_BATTLE_MENU_MARKS_C
void func_0028D0D0(unsigned int, unsigned int, int, int, int, void *);
int func_0028EED0(float *, float *);
void func_00292A90(unsigned char *);
void func_00293F90(float *, int *, float *, int *);
#endif

#ifndef SW2E_FILE_BATTLE_MINIMAP_C
void func_0020FFC0(int, int);
void func_002102C0(float, int, float *);
void func_00210580(int, int, int);
void func_002116F0(int);
void func_00211FB0(int, int *, unsigned char *);
void func_00212C00(int);
void func_002136F0(int);
void func_00213B40(int, int);
#ifndef SW2E_OWN_PROTO_func_00214040
void func_00214040(int);
#endif
#endif

#ifndef SW2E_FILE_BATTLE_MISSION_C
void func_003F5550(int);
unsigned int func_003F5560(void);
unsigned char **func_003F5570(void);
void func_003F55D0(int, int, int);
unsigned int func_003F55E0(void);
unsigned int func_003F55F0(void);
unsigned int func_003F5600(void);
void func_003F5610(unsigned int);
unsigned int func_003F5620(void);
int func_003F5630(void);
int func_003F5650(void);
void func_003F5690(void);
char *func_003F5760(void);
void func_003F5770(unsigned char *);
void func_003F57A0(void);
void func_003F57D0(void);
int func_003F5800(int, int);
int func_003F58A0(unsigned char **, unsigned char **);
int func_003F5970(unsigned char **, unsigned int);
int func_003F5A20(unsigned char **);
int func_003F5CE0(unsigned char **);
int func_003F5D50(unsigned char **);
int func_003F5D70(int *, int);
int func_003F5DA0(void);
int func_003F5DC0(void);
void func_003F5F00(void);
int func_003F61A0(int);
int func_003F61E0(int);
int func_003F6210(int);
int func_003F6250(int);
int func_003F6260(int);
int func_003F6270(int);
int func_003F62D0(int);
int func_003F6310(int);
void func_003F6390(void);
void func_003F65B0(void);
void func_003F65D0(void);
void func_003F65F0(void);
void func_003F6630(void);
void func_003F66B0(void);
int func_003F66C0(void);
int func_003F6700(void);
int func_003F6740(void);
int func_003F6780(void);
int func_003F67B0(void);
int func_003F67F0(void);
int func_003F6890(void);
int func_003F68C0(void);
int func_003F6910(void);
void func_003F69A0(void);
void func_003F69D0(void);
void func_003F6A00(void);
void func_003F6A90(void);
#endif

#ifndef SW2E_FILE_BATTLE_OFFICER_C
int func_001B92B0(void);
unsigned char *func_001B92F0(void);
unsigned char *func_001B9330(unsigned int);
unsigned char *func_001B9430(unsigned char *, unsigned char *);
int func_001B97E0(int, unsigned char *);
void func_001B9A40(unsigned char *);
void func_001B9BE0(unsigned char *, unsigned char *, unsigned char *, short, short);
void func_001BA3D0(unsigned char *);
void func_001BA480(unsigned char *, unsigned char *, unsigned char *, short, short, int);
void func_001BAF20(unsigned char *);
void func_001BB4F0(unsigned char *, unsigned char *);
void func_001BB5C0(unsigned char *, unsigned char *, int *);
void func_001BB6E0(float, int);
void func_001BB760(void);
void func_001BC280(void);
void func_001BC2C0(void);
void func_001BC540(void);
void *func_001BC650(unsigned int);
void func_001BC690(void);
void func_001BC710(void);
void *func_001BC7A0(unsigned int);
void *func_001BC830(unsigned int);
#endif

#ifndef SW2E_FILE_BATTLE_UNITS_C
void func_001724C0(void);
void func_00173970(void);
void func_00173A70(void);
void func_00174020(void);
void *func_001748B0(float, float, void *, unsigned int);
int func_00174CE0(int, void *);
void func_00175A60(unsigned int);
void func_00177530(int);
unsigned char *func_00177ED0(void);
void func_00177F80(void);
void func_001781C0(void);
void func_00178250(void);
void func_00178460(void);
void func_001784E0(float);
void func_00178CC0(void);
void func_001794D0(float *, float *);
void func_001796D0(void);
void func_00179700(int);
void func_0017A350(void);
void func_0017A400(int);
void func_0017A530(void);
void func_0017A640(void);
void func_0017A7B0(float *, const float *, const float *, const float *);
void func_0017A920(unsigned char *);
void func_0017AC50(unsigned char *);
unsigned int func_0017E560(unsigned char *, void *, float *);
void func_001806C0(unsigned char *);
void func_001809C0(unsigned char *);
#endif

#ifndef SW2E_FILE_BG_MANAGER_C
void func_003F8B30(int);
void func_003F8B80(void);
void func_003F8BB0(void);
void func_003F8C00(void);
void func_003F8E00(int);
int func_003F8E30(void);
void func_003F90A0(void);
void func_003F93B0(void);
int func_003F95E0(void);
#endif

#ifndef SW2E_FILE_BULLET_C
void func_001AC980(unsigned char *, unsigned char *, float *, float *, unsigned char *);
void func_001AD090(unsigned char *);
void func_001AE090(unsigned char *);
void func_001AE1A0(unsigned char *);
void func_001AE1D0(unsigned char *, unsigned char *);
void func_001AE4F0(void);
void func_001AE530(void);
#endif

#ifndef SW2E_FILE_CAM_ROUTE_MISC_C
void func_0017AFA0(unsigned char *);
void func_0017BB10(unsigned char *);
int func_001811A0(unsigned char *, float *, float *, int *, int *, unsigned char *, int);
int func_0018D180(unsigned char *, unsigned int *, int *);
void func_0018D2E0(unsigned char *, unsigned int *, int);
unsigned int func_0018D500(unsigned char *, unsigned int *);
#endif

#ifndef SW2E_FILE_CAMERA_C
int func_00161490(float *, void *);
void func_00161520(float *, void *);
float func_00161600(void *);
void func_00161650(float *, float *, float *, float *);
int func_00161790(float, void *, int *, float *, float *, int);
float func_00161D90(float, void *, int);
void func_00161E10(int *, void *, unsigned char *);
void func_00162130(int *);
void func_00162250(float, float, float, int *, float *);
void func_001626E0(int *, float *, float *, float, float, float, float);
int func_00162840(int *, float *, float *);
void func_00162B00(int *, float *, float *, void *, float *);
int func_00162C30(int *, float *, float *, float *, int);
void func_00163050(float, int *);
void func_00163380(float, int *);
void func_001635F0(float, int *);
void func_001637B0(float, int *);
void func_00163A20(float, int *);
void func_00163BA0(float, int *);
void func_00163F00(float, int *);
void func_00164270(float, float, int *);
#ifndef SW2E_OWN_PROTO_func_00164440
void func_00164440(float, float, int *);
#endif
void func_0029D9F0(float, float, float, float, unsigned char *, unsigned char *, unsigned char *, unsigned char *);
float func_0029DB50(float, float, float, float, float, float, float);
float func_0029DBC0(float, float, float, float, float, float, float);
float func_0029DD90(float, float, float, float, float);
float func_0029DDE0(float, float, float, float, float);
#endif

#ifndef SW2E_FILE_CMNPARTS_C
void func_001A8F00(void);
unsigned char *func_001A8F30(unsigned char **, unsigned char *, int, int);
void func_001A9030(void);
void func_001A9140(void);
void func_001A9350(void);
unsigned char *func_001A93A0(int, int, int, int, int, int, int, int);
void func_001A9450(unsigned char *, int, int, int, int, int, int, int, int);
void func_001A9B30(unsigned char *, unsigned int, int);
void func_001A9CE0(unsigned char *, int, int, int, int, int, int, int, int);
void func_001AA2B0(unsigned char *);
void func_001AA2C0(unsigned char *, int);
#ifndef SW2E_OWN_PROTO_func_001AA320
int func_001AA320(float, unsigned char *, unsigned int);
#endif
int func_001AB190(float, float, unsigned char *, unsigned int, float *, int, int, int, float *);
#ifndef SW2E_OWN_PROTO_func_001AB1D0
int func_001AB1D0(float, float, unsigned char *, unsigned int, unsigned int, float *, int, int, int, float *);
#endif
int func_001AB3A0(float, unsigned char *, unsigned char *);
#ifndef SW2E_OWN_PROTO_func_001AB430
int func_001AB430(float, float, unsigned char *, unsigned char *, float *, int, int, int, float *);
#endif
void func_001AB4E0(unsigned char *, unsigned char *, int, int, int, int, int, int, int, int, int, const unsigned int *, int, int);
void func_001AB9A0(unsigned char *, unsigned char *, int, int, int, int, int, int, int, int, int, int, int, int);
void func_001ABA00(unsigned char *, int, int, int, int, int, int, int, int, int, int, int, int);
void func_001ABA70(unsigned char *, int, int, int, int, int, int, int, int);
void func_001ABAB0(unsigned char *, unsigned int *, unsigned int *);
void func_001ABB00(unsigned char *, int, int, int, int, int, int, int, int, int, int, int, const unsigned int *, int, int);
void func_001ABB90(float, float, unsigned char *, int, float *, int, int, int);
#ifndef SW2E_OWN_PROTO_func_001ABCE0
void func_001ABCE0(float, float, unsigned char *, int, float *, const unsigned int *, int, int);
#endif
void func_001ABE40(unsigned char *, int, int, int, int, int, int, int, int, int);
void func_001ABEA0(unsigned char *, int, int, int, int, int, int, int, int, int, int, int, int, int);
void func_001ABF20(float, float, unsigned char *, int, int, float *, int, int, int);
void func_001AC0A0(unsigned char *, int, unsigned int *, unsigned int *);
void func_001AC0E0(void);
void func_001AC2A0(unsigned int);
void func_001AC3A0(void);
void func_001AC4C0(void);
void func_001AC4E0(float, float, float, float *);
unsigned char *func_001AC5F0(float, float, float *, float *, unsigned char *);
#endif

#ifndef SW2E_FILE_CUSTOM_OFFICER_C
int func_0039E5F0(void);
int func_0039E650(int);
unsigned char *func_0039E680(int);
unsigned char *func_0039E6A0(int);
unsigned int func_0039E6C0(int);
unsigned int func_0039E6E0(int);
#ifndef SW2E_OWN_PROTO_func_0039E700
unsigned char func_0039E700(int);
#endif
unsigned int func_0039E720(int);
unsigned int func_0039E740(int);
#ifndef SW2E_OWN_PROTO_func_0039E760
unsigned int func_0039E760(int);
#endif
#ifndef SW2E_OWN_PROTO_func_0039E780
unsigned char func_0039E780(int);
#endif
unsigned int func_0039E7A0(int);
unsigned int func_0039E7C0(int);
unsigned int func_0039E7E0(int);
unsigned int func_0039E800(int);
void func_0039E820(void);
unsigned int func_0039E880(int, int);
unsigned int func_0039E8A0(int, int);
void func_0039EB00(void);
short func_0039EE80(int);
short func_0039EEA0(int);
short func_0039EEC0(int);
short func_0039EEE0(int);
short func_0039EF00(int);
short func_0039EF20(int);
short func_0039EF40(int);
short func_0039EF60(int);
#endif

#ifndef SW2E_FILE_CUSTOM_OFFICER_DRAW_C
void func_003D3B50(int, int, int, int, int, int);
void func_003D3C10(void);
void func_003D3C60(void);
void func_003D3CD0(char *, char *, int, int, int, int, int);
float func_003D3E40(int, int);
void func_003D3F80(int, int, int, int, int, int);
void func_003D43D0(int, int, int, int, int, int);
void func_003D4770(unsigned char *);
void func_003D4C70(int, int, int);
void func_003D58F0(void);
void func_003D5AC0(int, int, int);
void func_003D5C60(void);
void func_003D67F0(void);
void func_003D6BA0(void);
void func_003D6CD0(void);
void func_003D6E00(void);
void func_003D7400(void);
void func_003D7670(void);
void func_003D78B0(int, int, unsigned char, int, int, int, int);
void func_003D7A10(void);
void func_003D7B10(void);
void func_003D7BE0(void);
void func_003D7C40(void);
void func_003D7CE0(void);
void func_003D7D50(void);
void func_003D7DC0(void);
void func_003D7E30(void);
void func_003D7EB0(void);
void func_003D7F20(void);
void func_003D7F90(void);
#endif

#ifndef SW2E_FILE_DISC_READER_C
void func_001158A0(char *, const char *);
int func_001159A0(void *, const char *, int);
int func_00115A50(void *, const char *, int);
int func_00115AC0(const char *);
int func_00115B70(int);
int func_00115BC0(void *);
int func_00115C70(void);
int func_00115C80(int);
void func_00115D40(void);
void func_00115DA0(const unsigned char *);
int func_00115E00(int, unsigned int, int, unsigned int, unsigned int);
int func_00115EC0(unsigned int, int, unsigned int, unsigned int);
int func_00116030(int, unsigned int, int, unsigned int, unsigned int);
int func_00116090(unsigned int, int, unsigned int, unsigned int);
int func_00116120(unsigned int, int, unsigned int, unsigned int);
int func_00116180(unsigned int, int, unsigned int, unsigned int);
int func_00116200(void);
void func_00116300(void *);
void func_00116520(void);
#endif

#ifndef SW2E_FILE_DRAW_LISTS_C
void func_001C7560(int, unsigned char *, unsigned int);
unsigned char *func_001C7DB0(int, float *, unsigned int);
unsigned char *func_001C7F30(int, float *, float *, unsigned int);
void func_001C8130(int, int, int, unsigned int, int);
unsigned char *func_001C8340(int, unsigned char *, int, unsigned int);
unsigned char *func_001C84B0(int, unsigned char *, int, unsigned int);
#ifndef SW2E_OWN_PROTO_func_001C8620
void func_001C8620(unsigned char *, int, unsigned char *, int, unsigned int);
#endif
int func_001C8780(int, int, int, unsigned int);
#ifndef SW2E_OWN_PROTO_func_001C87B0
int func_001C87B0(int, int, int, unsigned int);
#endif
int func_001C8810(int, int, int, unsigned int);
void func_001C8870(int);
void func_001C8950(int);
void func_001C8A00(void);
void func_001C8B30(void);
#ifndef SW2E_OWN_PROTO_func_001C8BE0
int func_001C8BE0(int, int);
#endif
void func_001C8E80(unsigned char *);
void func_001C8ED0(unsigned char);
void func_001C9070(void);
void func_001C9260(void);
void func_001C92D0(int);
void func_001C9390(void);
void func_001C94D0(int);
void func_001C9870(int);
unsigned int *func_001C98D0(unsigned int *, unsigned char *);
unsigned int *func_001C99B0(unsigned int *);
void func_001C9A40(void);
void func_001C9A90(void);
void func_001C9AC0(void);
void func_001C9BB0(void);
void func_001C9CB0(void);
void func_001C9D50(void);
void func_001C9E20(int);
void func_001C9FA0(int);
void func_001CA150(int);
void func_001CA2F0(int);
void func_001CA410(int);
void func_001CA520(float *, unsigned char *);
void func_001CA620(void);
unsigned int *func_001CA720(unsigned int *, unsigned char *, int);
unsigned int *func_001CAC90(float, unsigned int *, unsigned char *, unsigned int);
void func_001CAF50(unsigned char *);
void func_001CAFF0(void);
unsigned char *func_001CB320(void);
void func_001CB3D0(unsigned char *);
unsigned char *func_001CB3F0(void);
void func_001CB4A0(unsigned char *);
unsigned char *func_001CB4C0(void);
void func_001CB570(unsigned char *);
unsigned char *func_001CB590(void);
void func_001CB640(unsigned char *);
unsigned char *func_001CB660(void);
void func_001CB720(unsigned char *);
unsigned char *func_001CB740(void);
void func_001CB7F0(unsigned char *);
void func_001CB810(unsigned char *, int);
int func_001CB880(int, int, int);
void func_001CB970(unsigned char *, int, int, int);
void func_001CB9E0(void);
void func_001CBCE0(void);
unsigned int *func_001CBFB0(unsigned int *, unsigned char *, int, int, int, int, int, int);
void func_001CC500(unsigned int *, unsigned int *);
unsigned int *func_001CC580(unsigned int *, unsigned char *, unsigned char *, unsigned char *);
int func_001CC6C0(unsigned int, const float *);
unsigned int *func_001CC7C0(unsigned int *, unsigned char *);
unsigned int *func_001CC810(float, unsigned int *, unsigned int);
unsigned int *func_001CC880(unsigned int *, unsigned char *, unsigned char *, unsigned char *);
unsigned int *func_001CC970(unsigned int *, unsigned char *);
unsigned int *func_001CC9A0(unsigned int *);
unsigned int *func_001CC9C0(unsigned int *);
unsigned int *func_001CCA90(unsigned int *, unsigned char *);
unsigned int *func_001CCAC0(unsigned int *);
unsigned int *func_001CCAE0(unsigned int *);
unsigned int *func_001CCBB0(unsigned int *, unsigned char *);
unsigned int *func_001CCBE0(unsigned int *);
unsigned int *func_001CCC00(unsigned int *);
unsigned int *func_001CCCD0(unsigned int *);
unsigned int *func_001CCD20(unsigned int *, int, unsigned int);
void func_001CCFA0(unsigned char *);
#endif

#ifndef SW2E_FILE_DUEL_FRAMES_C
int func_00255620(unsigned char *);
void func_00255B00(unsigned char *);
int func_00255EA0(unsigned char *);
int func_00256620(unsigned char *);
void func_002577C0(unsigned char *);
void func_00257B20(unsigned char *);
#endif

#ifndef SW2E_FILE_DUEL_PARTS_C
int func_002540A0(void);
int func_00254550(int);
void func_00254580(int, int);
void func_00258050(unsigned char *);
int func_00259740(unsigned char *);
void func_0025B880(int, unsigned char *, int, int);
void func_00298A00(int, int, int, int, int, int, unsigned char *, int, int, int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_DUEL_VIEWS_C
void func_00257CD0(unsigned char *);
unsigned char *func_002582D0(unsigned char *);
void func_00258310(unsigned char *, unsigned char *);
void func_002586E0(unsigned char *, unsigned char *);
void func_00259230(int *);
void func_0025A550(int *);
int func_0025C3C0(unsigned char *, int, int, int, int);
int func_0025C850(unsigned char *, int, int, int, int);
#endif

#ifndef SW2E_FILE_EDIT_WINDOWS_C
void func_003D8030(void);
void func_003D80A0(void);
void func_003D8280(void);
void func_003D8300(void);
void func_003D83C0(void);
void func_003D8460(void);
void func_003D85E0(void);
void func_003D86A0(void);
void func_003D8700(void);
void func_003D87B0(void);
void func_003D8810(void);
void func_003D8870(void);
void func_003D88D0(void);
void func_003D8930(void);
void func_003D8A70(void);
void func_003D8CA0(void);
void func_003D8D90(void);
void func_003D8E40(void);
void func_003D8EE0(void);
void func_003D8F70(void);
void func_003D9080(void);
void func_003D9140(void);
void func_003D9250(void);
void func_003D9360(void);
void func_003DA750(void);
void func_003DA8D0(void);
int func_003DAA60(void);
int func_003DAC30(int);
void func_003DB120(int);
void func_003DB1E0(void *, int, void *);
void func_003DB220(int, void *);
void func_003DB400(int, int, int);
void func_003DB860(void);
void *func_003DB900(int);
void func_003DC040(void);
void func_003DC090(int, void *);
void func_003DC0E0(int, int, int);
void func_003DC110(void);
void func_003DC180(int, int, void *);
#endif

#ifndef SW2E_FILE_EFFECT_C
void func_001C0250(void);
void func_001C0340(void);
void func_001C0580(void);
void func_001C05E0(void);
void func_001C0610(void);
void func_001C06E0(void);
void func_001C07A0(void);
void func_001C08B0(void);
void func_001C0940(void);
void func_001C09C0(unsigned char *, unsigned char *);
void func_001C0B80(unsigned char *);
void func_001C0C50(unsigned char *);
void func_001C0CE0(unsigned char *);
int func_001C0D90(unsigned int *);
int func_001C0ED0(unsigned char *);
int func_001C10A0(unsigned char *);
void func_001C1230(void);
void func_001C1360(unsigned char *);
void func_001C1440(unsigned char *);
void func_001C1530(unsigned char *);
void func_001C15E0(unsigned char *, unsigned char *, unsigned int);
void func_001C1810(unsigned char *, unsigned char *);
void func_001C8CF0(unsigned int);
void func_0020F420(void);
void func_0024F8A0(void);
void func_002A8090(unsigned int, const float *);
#endif

#ifndef SW2E_FILE_EFFECT_GLOWS_C
unsigned char *func_0024CE50(float, int, unsigned int *, unsigned int *);
unsigned int func_0024E790(unsigned int, unsigned char *);
void func_0024EB90(int, unsigned int *, unsigned int *, unsigned int *, float *, float *, unsigned char *);
void func_0024F6B0(unsigned int, unsigned int, unsigned int);
void func_002510F0(unsigned char *, unsigned int *);
void func_00254330(unsigned char *, unsigned int, unsigned int, unsigned int);
void func_00254470(unsigned char *, float *, unsigned char *, unsigned char *);
void func_00254610(float, unsigned char *);
int func_00254880(unsigned char *, unsigned char *);
int func_00254A60(unsigned char *, unsigned char *);
void func_00254C60(unsigned char *, unsigned char *);
#endif

#ifndef SW2E_FILE_EFFECT_PARTS_C
void func_001C3490(unsigned char *, unsigned char *, unsigned int, unsigned char *);
void func_001C3800(unsigned char *, unsigned char *);
void func_001C3AB0(unsigned char *, unsigned char *, int, int, unsigned int);
int func_001C4050(float, float, unsigned char *, unsigned char *, float *, unsigned int, int);
int func_001C4200(float, float, unsigned char *, unsigned char *, float *, unsigned int, int);
void func_001C43A0(unsigned char *, unsigned int);
void func_001C45E0(unsigned char *, unsigned int);
void func_001C46F0(unsigned char *, float *);
void func_001C5640(unsigned char *, unsigned int, float *);
void func_001C5A00(unsigned char *, unsigned char *, unsigned int, unsigned int, float *);
void func_001C5E20(unsigned char *, unsigned char *);
void func_001C6010(unsigned char *);
void func_001C6230(unsigned int, float *, unsigned char *);
void func_001C64E0(float *, unsigned int, unsigned int);
int func_001C73A0(float, float, float *, unsigned int);
#endif

#ifndef SW2E_FILE_EMP_BATTLE_PICK_C
void func_003E9800(void);
void func_003E9C00(void);
void func_003EA200(int, int);
int func_003EA3F0(int, int *, int);
void func_003EA430(int, int, int, int, int, int, int);
int func_003EA660(int, int, int *, int);
void func_003EA820(int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_003EA850
void func_003EA850(int, int, int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_003EA880
void func_003EA880(int, int, int *, int, int, int, int);
#endif
int func_003EA8B0(int, int, int *, int);
void func_003EAA20(int, int, int, int, int *, int);
void func_003EAA50(int);
int func_003EAB60(int, int *);
int func_003EAC10(int);
int func_003EAD10(void);
void func_003EAFA0(void);
void func_003EB1A0(void);
void func_003EB650(void);
void func_003EB880(void);
void func_003EB9D0(void);
void func_003EBB20(void);
int func_003EBD10(void);
void func_003EC000(void);
void func_003EC220(void);
int func_003EC400(void);
void func_003EC4C0(void);
void func_003EC580(void);
void func_003EC6C0(void);
void func_003EC800(void);
void func_003EDC00(void);
void func_003EDE40(void);
void func_003EEE50(void);
int func_003EEF60(void);
void func_003EF1D0(char *, char *);
#endif

#ifndef SW2E_FILE_EMP_BATTLE_SETUP_C
int func_00369560(void);
int func_00369570(void);
void func_00369580(void);
void func_00369620(void);
int func_003696D0(int);
void func_00369750(int);
void func_003697C0(void);
void func_003697F0(void);
int func_00369810(void);
void func_00369820(void);
void func_00369880(int);
int func_00369890(int, int);
void func_003698F0(void);
void func_00369990(int);
void func_00369A50(void);
int func_00369AB0(void);
void func_00369BB0(unsigned int, unsigned int);
int func_00369C90(void);
void func_00369FB0(void);
void func_00369FE0(void);
void func_0036A560(void);
int func_0036A5B0(int, int, int *);
int func_0036A6C0(int, int *);
void func_0036A7A0(void);
int func_0036A870(void);
void func_0036A9B0(void);
void func_0036AA20(void);
int func_0036AA60(void);
int func_0036B120(void);
void func_0036B170(int *);
int func_0036B1E0(void);
int func_0036B1F0(void);
int func_0036B200(void);
int func_0036B260(void);
int func_0036B280(int);
int func_0036B2F0(void);
int func_0036B310(void);
int func_0036B330(void);
unsigned int func_0036B340(unsigned int, unsigned int);
unsigned int func_0036B3A0(unsigned int, unsigned int);
int func_0036B400(unsigned int, unsigned int);
int func_0036B4A0(int, int);
unsigned int func_0036B4D0(int, int, int);
unsigned int func_0036B510(unsigned int);
unsigned int func_0036B580(int);
unsigned int func_0036B6C0(int, int);
unsigned int func_0036B6F0(int);
unsigned int func_0036B720(int);
int func_0036B820(unsigned int, unsigned int, unsigned char);
int func_0036B880(unsigned int, unsigned int);
int func_0036B8C0(unsigned int);
int func_0036B940(unsigned int, unsigned int);
int func_0036B980(unsigned int);
unsigned char func_0036B9B0(int);
unsigned char func_0036B9D0(void);
int func_0036BA20(int, int);
int func_0036BA40(int);
int func_0036BA60(int);
int func_0036BA80(int *, unsigned int);
void func_0036BC40(void);
int func_0036C4B0(unsigned int);
void func_0036CE50(void);
void func_0036CEF0(void);
void func_0036CFC0(void);
void func_0036D000(void);
void func_0036D130(int, int, int);
void func_0036D150(int);
void func_0036D170(void);
void func_0036D180(int, unsigned char *);
void func_0036D230(int);
int func_0036D2E0(void);
unsigned int func_0036D300(void);
int func_0036D310(void);
int func_0036D350(int, int);
int func_0036D380(int, int);
int func_0036D3B0(int);
int func_0036D400(int);
int func_0036D480(int);
int func_0036D500(int);
int func_0036D550(int);
int func_0036D5A0(unsigned int);
int func_0036D620(int);
int func_0036D6A0(int);
int func_0036D6D0(void);
int func_0036D700(void);
int func_0036D740(void);
int func_0036D780(void);
int func_0036D7E0(void);
int func_0036D850(int, int);
int func_0036D970(int, int, int, int);
int func_0036DB00(int, int);
int func_0036DBA0(int, int);
int func_0036DC00(int);
int func_0036DC30(int, int);
int func_0036DC80(int, int);
void func_0036E110(void);
void func_0036E130(void);
void func_0036E3C0(void);
void func_0036E400(int, int);
unsigned char **func_0036E680(unsigned int);
void func_0036EEB0(int, int);
void func_0036EEE0(int, int);
void func_0036EF20(int);
void func_0036EF70(int, int);
int func_0036EFA0(unsigned int);
int func_0036F180(unsigned int);
int func_0036F5C0(int);
#endif

#ifndef SW2E_FILE_EMP_CMD_MISC_C
unsigned int func_003C0060(void);
int *func_003C0070(void);
void func_003C0080(int *);
void func_003C0090(void);
void func_003C00D0(void);
void func_003C0110(void);
void func_003C0150(void);
void func_003C0190(void);
int func_003C01D0(void);
void func_003C0250(void);
int func_003C0290(void);
void func_003C0310(void);
void func_003C0340(void);
void func_003C0380(void);
void func_003C05D0(void);
int func_003C0610(void);
int func_003C0720(void);
void func_003C0730(void);
void func_003C0770(void);
int func_003C0790(int);
int func_003C07D0(int);
int func_003C0830(int);
int func_003C0890(int);
void func_003C0900(void);
int func_003C09B0(int);
int func_003C0C60(int, int);
int func_003C0D20(int);
int func_003C0F40(int, int);
int func_003C0FE0(int, int);
int func_003C1080(int, int);
int func_003C1120(int);
int func_003C1200(int, int);
int func_003C1330(int, int);
int func_003C1460(int, int, int);
int func_003C1580(int, int, int, unsigned int, unsigned int, unsigned int, unsigned int);
int func_003C16F0(int, int, int);
int func_003C1850(void);
int func_003C18A0(int, int);
void func_003C1990(void);
void func_003C19D0(int);
int func_003C1B70(int);
int func_003C1BC0(int, int, int);
int func_003C1ED0(int, int);
int func_003C2090(int, int);
int func_003C2180(void);
int func_003C2320(void);
int func_003C2360(void);
int func_003C23A0(void);
int func_003C2490(int);
int func_003C2570(void);
int func_003C25E0(int);
int func_003C26C0(int);
int func_003C27A0(int, unsigned int, unsigned int, unsigned int, unsigned int);
int func_003C28F0(int, int);
int func_003C29C0(void);
int func_003C2A60(int);
int func_003C2AE0(int, int);
int func_003C2C60(unsigned int, unsigned int, int);
int func_003C2DD0(unsigned int, unsigned int);
int func_003C2E90(int, int);
int func_003C2FD0(void);
int func_003C3040(void);
int func_003C3060(int);
void func_003C3170(void);
void func_003C31C0(void);
void func_003C3360(void);
int func_003C33A0(void);
int func_003C3440(void);
int func_003C34E0(void);
unsigned int func_003C3580(void);
int func_003C3650(void);
int func_003C36E0(void);
int func_003C3770(void);
int func_003C3800(void);
int func_003C3980(void);
int func_003C3A20(void);
int func_003C3AC0(void);
int func_003C4000(void);
int func_003C40E0(void);
int func_003C4240(void);
int func_003C43B0(void);
int func_003C4570(void);
int func_003C45D0(void);
int func_003C46D0(void);
int func_003C4740(void);
int func_003C47B0(void);
int func_003C48A0(void);
int func_003C4910(void);
int func_003C4990(void);
int func_003C4E30(void);
int func_003C4EA0(void);
int func_003C4FF0(void);
int func_003C5050(void);
int func_003C5190(void);
int func_003C5210(void);
int func_003C52B0(void);
int func_003C5380(void);
int func_003C5420(void);
int func_003C54A0(void);
int func_003C5580(void);
int func_003C5620(void);
int func_003C56B0(void);
int func_003C58B0(void);
int func_003C5980(void);
int func_003C5A70(void);
int func_003C5AF0(void);
int func_003C5BC0(void);
int func_003C5C70(void);
int func_003C5CF0(void);
int func_003C5DA0(void);
int func_003C5E60(void);
int func_003C5F10(void);
int func_003C5FE0(void);
int func_003C60B0(void);
int func_003C6170(void);
int func_003C6250(void);
int func_003C62D0(void);
int func_003C6390(void);
int func_003C6460(void);
int func_003C6500(void);
int func_003C65A0(void);
int func_003C6640(void);
int func_003C66E0(void);
int func_003C6790(void);
int func_003C6830(void);
int func_003C68E0(void);
int func_003C69B0(void);
int func_003C6A20(void);
int func_003C6AC0(void);
int func_003C6B40(void);
int func_003C6C20(void);
int func_003C6D00(void);
int func_003C6DE0(void);
int func_003C6EA0(void);
int func_003C6F60(void);
int func_003C7010(void);
int func_003C7080(void);
int func_003C70E0(void);
int func_003C7160(void);
int func_003C71E0(void);
int func_003C7260(void);
int func_003C72E0(void);
int func_003C7360(void);
int func_003C7400(void);
int func_003C74D0(void);
int func_003C76C0(void);
int func_003C77A0(void);
int func_003C7910(void);
int func_003C7A50(void);
int func_003C7B40(void);
int func_003C7C70(void);
int func_003C7D00(void);
int func_003C7D80(void);
int func_003C7DF0(void);
int func_003C7EE0(void);
int func_003C7F70(void);
int func_003C8000(void);
int func_003C8090(void);
int func_003C8190(void);
int func_003C8240(void);
int func_003C82E0(void);
int func_003C83B0(void);
int func_003C84B0(void);
int func_003C8510(void);
int func_003C8580(void);
int func_003C85F0(void);
int func_003C8690(void);
int func_003C8760(void);
int func_003C87E0(void);
int func_003C8860(void);
int func_003C8900(void);
int func_003C89E0(void);
int func_003C8A60(void);
int func_003C8B40(void);
int func_003C8BC0(void);
int func_003C8C60(void);
int func_003C8D00(void);
int func_003C8D80(void);
int func_003C8E00(void);
int func_003C8E80(void);
int func_003C8F20(void);
int func_003C8FC0(void);
int func_003C9060(void);
int func_003C9100(void);
int func_003C91A0(void);
int func_003C9240(void);
int func_003C9340(void);
int func_003C9420(void);
int func_003C94A0(void);
int func_003C9500(void);
int func_003C95D0(void);
int func_003C96A0(void);
int func_003C9780(void);
int func_003C9800(void);
int func_003C9990(void);
int func_003C9B00(void);
int func_003C9C40(void);
int func_003C9CB0(void);
int func_003C9D30(void);
int func_003C9DE0(void);
int func_003C9EE0(void);
int func_003C9F60(void);
int func_003C9FE0(void);
int func_003CA060(void);
int func_003CA0E0(void);
int func_003CA150(void);
int func_003CA1C0(void);
int func_003CA230(void);
int func_003CA390(void);
int func_003CA530(void);
int func_003CA5B0(void);
int func_003CA630(void);
int func_003CA6A0(void);
int func_003CA780(void);
int func_003CA860(void);
int func_003CA900(void);
int func_003CA9A0(void);
int func_003CAA30(void);
int func_003CAAB0(void);
int func_003CAB20(void);
int func_003CAC10(void);
int func_003CACC0(void);
int func_003CADD0(void);
int func_003CAEC0(void);
int func_003CAF80(void);
int func_003CB000(void);
int func_003CB070(void);
int func_003CB130(void);
int func_003CB1C0(void);
int func_003CB280(void);
int func_003CB3A0(void);
int func_003CB400(void);
int func_003CB470(void);
int func_003CB4F0(void);
int func_003CB570(void);
int func_003CB600(void);
int func_003CB6B0(void);
int func_003CB720(void);
int func_003CB7B0(void);
int func_003CB850(void);
int func_003CB900(void);
int func_003CB9B0(void);
int func_003CBA40(void);
int func_003CBB00(void);
int func_003CBDF0(void);
int func_003CBEB0(void);
int func_003CBFA0(void);
int func_003CC070(void);
int func_003CC120(void);
int func_003CC1F0(void);
int func_003CC270(void);
int func_003CC2F0(void);
int func_003CC370(void);
int func_003CC3F0(void);
int func_003CC470(void);
int func_003CC550(void);
int func_003CC600(void);
int func_003CC6B0(void);
int func_003CC730(void);
int func_003CC7B0(void);
int func_003CC820(void);
int func_003CC900(void);
int func_003CC9D0(void);
int func_003CCAD0(void);
int func_003CCB50(void);
int func_003CCBC0(void);
int func_003CCC70(void);
int func_003CCCF0(void);
int func_003CCD70(void);
int func_003CCE20(void);
int func_003CCEF0(void);
int func_003CCF70(void);
int func_003CCFF0(void);
int func_003CD110(void);
int func_003CD250(void);
int func_003CD2D0(void);
int func_003CD460(void);
int func_003CD530(void);
int func_003CD5B0(void);
int func_003CD640(void);
int func_003CD6B0(void);
int func_003CD730(void);
int func_003CD7C0(void);
int func_003CD8A0(void);
int func_003CD950(void);
int func_003CD9D0(void);
int func_003CDA50(void);
int func_003CDAD0(void);
int func_003CDBC0(void);
int func_003CDCA0(void);
int func_003CDD60(void);
int func_003CDE20(void);
int func_003CDEB0(void);
int func_003CDF30(void);
int func_003CDFA0(void);
int func_003CE030(void);
int func_003CE0B0(void);
int func_003CE140(void);
int func_003CE1D0(void);
int func_003CE260(void);
int func_003CE360(void);
#endif

#ifndef SW2E_FILE_EMP_CMD_PICK_C
int *func_00335050(void);
void func_00335060(void *);
void func_00335090(int *);
void func_00335300(int, int, int, int, int, int);
void func_003354D0(void);
void func_003356D0(void);
int func_003357D0(void);
void func_00335A10(void);
void func_00335AA0(void);
void func_00335CA0(void);
void func_00335D60(void);
void func_00335DA0(void);
int func_00335DE0(void);
void func_00335E90(void);
int *func_00335EE0(void);
void func_00335EF0(int *);
int func_00335F20(int);
void func_00335FC0(void);
void func_00336040(unsigned int *);
unsigned int func_003360B0(int);
unsigned int func_00336230(int, unsigned int);
unsigned int func_003363A0(int, int);
unsigned int func_00336450(int, int);
unsigned int func_00336560(int, int, int);
unsigned int func_003366C0(int, int, int, unsigned int *, int, unsigned int *, unsigned int);
void func_00336980(unsigned int *, int);
void func_00336AE0(int, int, int, unsigned int *);
void func_00336FD0(int, int, int, unsigned int *);
void func_00337230(int, int, int, unsigned int *, int);
void func_003375A0(int, int, int, unsigned int *);
void func_003378A0(void);
void func_003378E0(void);
void func_003379A0(void);
int func_00337A10(int);
void func_00337A70(void);
void func_00337AB0(void);
void func_00337D30(void);
int func_00337D50(int);
int func_00337E00(void);
void func_00337ED0(void);
int func_00337F30(void);
void func_00337FF0(void);
void func_0037E230(int, int, int, int, int, int, int, int, int, int);
void func_0037E480(int, int, int, int, int, char *, int, int, int);
void func_0037E920(int, int, int, int, int, char *, int);
#endif

#ifndef SW2E_FILE_EMP_CMD_STATE_C
int func_0032E760(void);
void func_0032E780(void);
short func_0032E790(void);
void func_0032E7A0(int);
int func_0032E7B0(void);
void func_0032E7C0(void);
void func_0032E800(void);
void func_0032E830(void);
void func_0032E870(void);
void func_0032E8A0(int, int);
int func_0032E8E0(int);
void func_0032E910(int);
unsigned int func_0032E950(void);
void func_0032E960(int);
void func_0032E9E0(int);
void func_0032EA30(int);
void func_0032EA80(int);
int func_0032EAA0(void);
void func_0032EAB0(int, int *, int *);
int func_0032EAC0(void);
int func_0032EAE0(int);
int func_0032EB00(void);
int func_0032EB10(void);
int func_0032EB40(int, int, int);
int func_0032EC50(int, int, int, int);
int func_0032ED30(int, int, int, int);
int func_0032EE10(int);
int func_0032EEB0(void);
unsigned int func_0032EED0(void);
int func_0032EF20(void);
int func_0032EF40(void);
int func_0032EF60(void);
int func_0032EF80(void);
int func_0032EFA0(void);
void func_0032EFC0(void);
unsigned char *func_0032F040(int);
int func_0032F060(int);
int func_0032F090(int);
int func_0032F140(int);
int func_0032F170(int, int);
int func_0032F1A0(int, int);
int func_0032F1D0(int);
int func_0032F2A0(int);
int func_0032F3D0(unsigned int);
#ifndef SW2E_OWN_PROTO_func_0032F420
int func_0032F420(int);
#endif
void func_0032F530(void);
void func_0032F5A0(void);
void func_0032F640(void);
void func_0032F670(void);
void func_0032F6C0(char *, char *);
void func_0032F770(int);
int func_0032F780(void);
void func_0032F790(void);
int func_0032F950(unsigned int);
void func_0032FEB0(void);
void func_0032FEF0(int);
int func_0032FF00(void);
void func_0032FF10(int);
int func_0032FF20(void);
void func_0032FF30(void);
#endif

#ifndef SW2E_FILE_EMP_CMD_STEPS_C
unsigned int func_0037DA70(int);
int func_0037DAB0(int);
void func_0037E950(int, int, int, int, int);
void func_0037EAA0(int, int, int, int, int);
void func_0037EB40(unsigned char *, int, int);
void func_00380810(int, int, int, int, int);
void func_003808D0(int, int, int, int, int);
void func_00380990(int, int, int, int);
void func_00381390(float, int, int, int, int, int, int *);
void func_00381DF0(int, int, int, int, int, int);
void func_00381FF0(int, int, int, int, int);
void func_00382310(int, int, int);
void func_00382410(unsigned char *, int);
void func_00382590(unsigned char *, int);
int func_00382620(int);
void func_00382690(int, int, int, int, int, int, int);
void func_00383050(unsigned char *, int, int, int, int, int);
void func_00383880(int, int, int, int, int, int, int, int, int);
int func_00383B10(int);
void func_00383D70(unsigned char *);
void func_00383D80(unsigned char *);
void func_00387A10(int, int, unsigned char);
void func_00388140(int);
void func_003882C0(int *);
int func_003886D0(void);
void func_00388710(void);
int func_00388DA0(void);
void func_003890B0(int);
void func_003890C0(int);
int func_00389150(unsigned char *);
int func_003891D0(unsigned char *);
int func_003892C0(unsigned char *);
int func_003893C0(unsigned char *);
int func_003895B0(unsigned char *);
int func_00389640(unsigned char *);
int func_003896E0(unsigned char *);
int func_003897F0(unsigned char *);
int func_00389870(unsigned char *);
int func_00389960(unsigned char *);
int func_003899E0(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_00389B40
void func_00389B40(int, int, unsigned char *);
#endif
void func_00389E40(unsigned char *, unsigned char *, int);
int func_0038A010(unsigned char *, unsigned int *, unsigned int *, int *);
int func_0038A3D0(unsigned char *);
int func_0038A470(unsigned char *);
int func_0038A5D0(unsigned char *);
int func_0038A8F0(unsigned char *);
int func_0038AA30(unsigned char *);
int func_0038AAB0(unsigned char *);
int func_0038AB70(unsigned char *);
void func_0038AB80(unsigned char *);
void func_0038B1E0(unsigned char *);
void func_0038B2A0(unsigned char *);
void func_0038B370(unsigned char *);
void func_0038B380(unsigned char *);
void func_0038B390(unsigned char *);
void func_0038B3A0(unsigned char *);
void func_0038B3B0(unsigned char *);
void func_0038B780(unsigned char *);
void func_0038B9B0(unsigned char *);
void func_0038BAA0(unsigned char *);
void func_0038BB50(unsigned char *);
void func_0038BCA0(unsigned char *);
void func_0038BE00(int, int, int);
void func_0038BFD0(unsigned char *);
void func_0038C0F0(unsigned char *);
void func_0038C230(unsigned char *);
void func_0038C240(unsigned char *);
void func_0038C350(unsigned char *);
void func_0038C360(unsigned char *);
int func_0038C370(int);
int func_0038C400(int);
int func_0038C5A0(unsigned char *);
unsigned char *func_0038C6E0(void);
void func_0038C800(void);
void func_0038C870(unsigned char *);
void func_0038C910(void);
int func_0038D180(int, int);
void func_0038DE60(void);
void func_0038F4B0(void);
void func_0038F9D0(void);
void func_003906F0(void);
void func_00391CC0(void);
void func_00391DA0(void);
void func_003923A0(void);
void func_00392790(int);
void func_00392A10(void);
#endif

#ifndef SW2E_FILE_EMP_CQ_MAIN_C
#ifndef SW2E_OWN_PROTO_func_0030CCB0
unsigned char *func_0030CCB0(void);
#endif
#ifndef SW2E_OWN_PROTO_func_0030CCC0
unsigned char *func_0030CCC0(void);
#endif
unsigned char *func_0030CCD0(void);
void func_0030CCE0(void);
void func_0030CD60(void);
void func_0030CD80(unsigned char *);
void func_0030CE90(int);
void func_0030CEF0(void);
void func_0030CF50(unsigned char *);
void func_0030CF70(void);
void func_0030CF90(unsigned int, unsigned int, unsigned int);
void func_0030D010(int, unsigned int *, int);
void func_0030D0A0(int, unsigned int);
unsigned int func_0030D0C0(int);
void func_0030D0E0(int, unsigned int);
unsigned int func_0030D100(int);
void func_0030D120(int, int);
int func_0030D150(void);
int func_0030D170(unsigned int);
int func_0030D1D0(int, int, int, int);
void func_0030D2B0(void);
int func_0030D370(void);
int func_0030D3F0(void);
int func_0030D470(int);
int func_0030D530(int);
int func_0030D560(int);
void func_0030D580(unsigned char *);
void func_0030D6B0(unsigned char *);
void *func_0030D7D0(void);
void *func_0030D7E0(void);
void *func_0030D7F0(void);
void *func_0030D800(void);
void *func_0030D810(void);
void func_0030D820(void);
void func_0030D860(void);
void func_0030D8D0(void);
void func_0030D9E0(int, int);
void func_0030DB30(int);
void func_0030DB50(void);
void func_0030DB70(void);
void func_0030DC10(int);
void func_0030DD10(int);
int func_0030DD70(void);
void func_0030DDB0(void);
int func_0030DF10(void);
int func_0030DFA0(void);
void func_0030E090(int);
int *func_0030E0F0(void);
void func_0030E100(void);
void func_0030E140(int, unsigned int, int, int);
int func_0030E1F0(void);
void func_0030E200(int);
void func_0030E210(void);
void func_0030E240(void);
void *func_0030E2C0(void);
void func_0030E2D0(void);
void func_0030E390(int, int, int, int, int *, int);
int func_0030E4D0(void);
void func_0030E4E0(int);
void func_0030E4F0(void);
void func_0030E500(void);
void func_0030E510(void);
void func_0030E520(void);
void func_0030E560(void);
void func_0030E570(void);
void func_0030E590(void);
void func_0030E5B0(void);
void func_0030E5F0(void);
void func_0030E630(void);
void func_0030E700(void);
void func_0030E710(void);
void func_0030E790(void);
void func_0030E820(void);
void func_0030E8C0(void);
void func_0030E900(void);
void func_0030EA60(void);
void func_0030EBB0(void);
void func_0030ED50(void);
void func_0030EDC0(void);
void func_0030EFF0(void);
void func_0030F150(void);
void func_0030F170(void);
void func_0030F1B0(int);
void func_0030F240(void);
int func_0030F2E0(unsigned int, unsigned int);
unsigned int func_0030F500(int, unsigned int);
int func_0030F750(int, unsigned int, int, int);
void func_0030FBA0(void);
void func_0030FC10(void);
void func_0030FC60(void);
void func_0030FD00(void);
void func_0030FF70(void);
void func_003100E0(void);
int func_003103E0(void);
void func_003104D0(void);
void func_00310C80(void);
void func_00310D90(void);
void func_00310E60(void);
void func_00311010(void);
void func_00311100(void);
void func_00311170(void);
void func_00311260(void);
void func_00311380(void);
void func_00311490(void);
void func_00311670(int, int);
void func_00311710(unsigned int, int, int);
int func_003117C0(unsigned int, int, int);
int func_00311C30(int, int);
int func_00311CC0(unsigned int, unsigned int, int);
int func_00311F70(unsigned int, unsigned int, int, int);
void func_00312090(void);
void func_00312400(void);
void func_00312590(void);
void func_00312660(void);
void func_003127F0(void);
void func_00312980(void);
void func_00312E70(void);
void func_00312FD0(void);
void func_00313100(void);
int func_00313230(void);
int func_00313430(void);
void func_00313450(void);
void func_003135B0(void);
void func_003137C0(void);
int func_003138D0(void);
int func_00313A90(void);
void func_00313AC0(int, int);
int func_00313B30(int);
int func_00313B90(int);
int func_00313BF0(int);
int func_00313C30(int);
int func_00313C70(int);
int func_00313CB0(int);
unsigned int func_00313D10(int);
int func_00313D50(int);
int func_00313DB0(unsigned int, int);
int func_00313F20(int);
int func_00313F40(int);
int func_00313F80(int);
int func_00313FC0(unsigned int, int, int);
int func_00314000(int *);
int func_00314030(int, int);
int func_00314910(int, int);
int func_00314960(int *);
int func_00314BA0(int, unsigned int *, int);
int func_00314C40(int, unsigned int, unsigned int *, int);
int func_003152B0(int, int *, int, int);
int func_003154F0(int, int *);
void func_00315510(void *, int);
int func_003156E0(void *);
int func_00315780(void *);
int func_00315990(void *);
int func_00315C70(void *);
int func_00315DD0(void *);
int func_00315F30(void *);
int func_00315FD0(void *);
int func_003160B0(void *);
int func_00316130(int *);
int func_00316220(void *);
int func_00316420(void *);
int func_00316710(void *);
int func_003168E0(void *);
int func_00316AB0(void *);
int func_00316C80(void *);
int func_00316F50(void *);
int func_00316FF0(void *);
int func_00317090(void *);
int func_00317100(void *);
int func_00317380(int, int);
int func_00317540(void *);
int func_003178C0(void *);
int func_00317960(void *);
int func_00317A00(void *);
int func_00317AB0(void *);
int func_00317B30(void *);
int func_00317BB0(void *);
int func_00317C30(void *);
int func_00317D40(void *);
int func_00317E10(void *);
int func_00317E80(void *);
int func_003181C0(void *);
int func_003183A0(void *);
int func_00318560(unsigned int, int);
int func_00318610(void *);
int func_003187F0(void *);
int func_00318A90(unsigned int, unsigned int, int, int *, int *);
void func_00318BA0(void *);
int func_00318CF0(void *);
int func_00318D40(void *);
int func_00318D90(void *);
int func_00318DE0(void *);
void func_00318E60(void *);
int func_00318F70(void *);
int func_00318FC0(void *);
int func_00319010(void *);
int func_00319060(void *);
int func_00319130(void *);
int func_00319200(void *);
int func_003192A0(void *);
int func_00319750(void *);
int func_00319800(void *);
int func_00319BE0(void *);
int func_00319C50(int *, int, int);
int func_00319D70(int *, int *, int, int);
int func_00319EA0(int, int);
int func_0031A040(void *);
int func_0031A4D0(void *);
int func_0031A740(void *);
int func_0031A9B0(void *);
int func_0031AB10(void *);
int func_0031AEA0(void *);
int func_0031B7A0(void *);
int func_0031B840(void *);
int func_0031B8B0(void *);
int func_0031BA40(void *);
int func_0031BC30(void *);
void func_0031BCA0(void *);
int func_0031BD90(void *, int);
void func_0031BF70(unsigned int, int);
void func_0031C0A0(int, unsigned int *, int);
void func_0031C410(int, int);
void func_0031C520(int, int);
int func_0031C5C0(void *, int);
void *func_0031D680(void);
int func_0031D690(void *);
unsigned char *func_0031D6C0(void);
void func_0031D6D0(int *, int);
void func_0031D830(void *);
void func_0031DA90(void);
void func_0031DAB0(void);
void func_0031DB50(void);
void func_0031DBE0(void);
int func_0031DD00(int);
int func_0031DDB0(void);
void func_0031DF40(int);
void func_0031DF90(void);
int func_0031DFE0(int, int);
void func_0031E870(void);
void func_0031E9A0(void);
void func_0031EA10(void);
void func_0031EB20(void);
int func_0031EBC0(void);
void func_0031EC60(void);
void func_0031ECE0(void);
void func_0037DAD0(void *);
#endif

#ifndef SW2E_FILE_EMP_EV_STILL_C
unsigned char *func_00329D20(int);
unsigned short *func_00329D40(void);
void *func_00329D60(void);
void func_00329D70(int);
void func_00329D80(int);
int func_00329D90(void);
int func_0032A170(int, int);
int func_0032A1D0(int);
char *func_0032A220(int);
char *func_0032A260(int, int);
void func_0032A2C0(char *, int *);
unsigned short *func_0032A350(unsigned short *);
unsigned short *func_0032A3D0(unsigned short *);
unsigned short *func_0032A470(unsigned short *);
int func_0032A650(char *, char *, int);
void func_0032A750(int);
unsigned short *func_0032AD20(unsigned short *);
unsigned short *func_0032ADC0(unsigned short *);
unsigned short *func_0032B000(unsigned short *);
unsigned short *func_0032B010(unsigned short *);
unsigned short *func_0032B020(unsigned short *);
unsigned short *func_0032B0A0(unsigned short *);
void func_0032B0C0(int);
int func_0032B170(void);
int func_0032B180(void);
unsigned short *func_0032B1C0(unsigned short *);
unsigned short *func_0032B1F0(unsigned short *);
unsigned short *func_0032B240(unsigned short *);
unsigned short *func_0032B270(unsigned short *);
unsigned short *func_0032B2C0(unsigned short *);
unsigned short *func_0032B340(unsigned short *);
unsigned short *func_0032B3F0(unsigned short *);
unsigned short *func_0032B520(unsigned short *);
unsigned short *func_0032B530(unsigned short *);
unsigned short *func_0032B540(unsigned short *);
unsigned short *func_0032B550(unsigned short *);
unsigned short *func_0032B560(unsigned short *);
unsigned short *func_0032B570(unsigned short *);
void func_0032B5B0(void);
void func_0032B640(void);
void func_0032B660(void);
void func_0032B730(int);
void func_0032B760(void);
void func_0032B950(void);
void func_0032BAF0(void);
void func_0032BB10(void);
void func_0032BB30(void);
int func_0032BB70(void);
void func_0032BBD0(void);
unsigned char *func_0032C050(void);
void func_0032C060(int);
void func_0032C080(void);
void func_0032C7F0(void);
void func_0032C890(void);
void func_0032C8C0(void);
void func_0032C8F0(void);
int func_0032C920(int);
unsigned char *func_0032C9D0(void);
void func_0032C9E0(void);
void func_0032CD60(void);
void func_0032CE10(void);
void func_0032CE80(void);
void func_0032CEB0(void);
int func_0032CEE0(void);
void func_0032CF00(const unsigned char *);
void func_0032CFC0(void);
void func_0032D0E0(void);
void func_0032D110(void);
void func_0032D150(void);
int func_0032D180(int);
char *func_0032D270(int);
void func_0032D2F0(int);
void func_0032D8B0(void);
void func_0032D900(void);
void func_0032D950(void);
#endif

#ifndef SW2E_FILE_EMP_FLD_BASE_C
int func_00348890(unsigned char *, int);
unsigned int func_00348930(unsigned int);
unsigned int func_003489E0(unsigned char *, int);
int func_00348AE0(int, int);
unsigned int func_00348BA0(unsigned char *);
unsigned int func_00348C90(unsigned char *);
unsigned char func_00348D20(unsigned char *);
int func_00348E80(unsigned char *);
int func_00348EB0(unsigned char *, unsigned char *);
int func_00348F90(unsigned char *, unsigned char *);
int func_00348FF0(unsigned char *, unsigned char *);
int func_00349010(unsigned char *);
int func_00349050(unsigned char *, unsigned char *);
int func_00349120(unsigned char *, unsigned char *);
int func_00349200(unsigned char *, unsigned char *);
int func_003492D0(unsigned char *, unsigned char *);
int func_003493C0(unsigned char *, unsigned char *);
int func_00349450(unsigned char *, unsigned char *);
int func_003494E0(unsigned char *, unsigned char *);
int func_00349560(unsigned char *, unsigned char *);
int func_00349600(unsigned char *, unsigned char *);
int func_003496E0(unsigned char *, unsigned char *);
int func_00349800(unsigned char *, unsigned char *);
int func_003498B0(unsigned char *, unsigned char *);
void func_00349A80(unsigned char *, int);
void func_00349AF0(unsigned char *, int);
short func_00349B30(unsigned char *);
short func_00349BE0(unsigned char *);
float func_00349CA0(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_0034A020
void func_0034A020(unsigned char *, unsigned char);
#endif
int func_0034A1C0(unsigned char *);
int func_0034A200(unsigned char *);
void func_0034A250(unsigned char *, unsigned char *, float *);
void func_0034A430(unsigned char *, unsigned char);
unsigned int func_0034A440(unsigned char *);
unsigned short func_0034A450(unsigned char *);
unsigned short func_0034A470(unsigned char *);
unsigned short func_0034A490(unsigned char *);
unsigned short func_0034A4B0(unsigned char *);
unsigned short func_0034A4D0(unsigned char *);
unsigned short func_0034A4F0(unsigned char *);
unsigned short func_0034A510(unsigned char *);
unsigned short func_0034A530(unsigned char *);
unsigned short func_0034A550(unsigned char *);
unsigned short func_0034A570(unsigned char *);
unsigned short func_0034A590(unsigned char *);
int func_0034A630(unsigned char *);
int func_0034A660(unsigned char *, unsigned char *);
int func_0034A6C0(unsigned char *, unsigned char *);
int func_0034A6F0(unsigned char *, unsigned char *);
int func_0034A710(unsigned char *, unsigned char *);
unsigned char *func_0034A740(unsigned char *);
unsigned int func_0034A790(unsigned char *);
unsigned int func_0034A7F0(unsigned char *);
int func_0034A890(unsigned char *);
int func_0034A8D0(int);
int func_0034A8E0(int, int);
int func_0034A900(int, int);
int func_0034A920(int, int, int);
int func_0034A950(int, int, int);
int func_0034A970(int, int, int);
int func_0034A9A0(int, int, int);
int func_0034A9C0(int);
unsigned char *func_0034A9D0(int);
unsigned char *func_0034AA10(int, int);
unsigned char *func_0034AA50(int, int);
unsigned char *func_0034AA90(int, int, int);
unsigned char *func_0034AAD0(int, int, int);
unsigned char *func_0034AB10(int, int, int);
unsigned char *func_0034AB50(int, int, int);
unsigned char *func_0034AB90(int);
unsigned char *func_0034ABD0(int);
unsigned char *func_0034AC40(int, int);
unsigned char *func_0034AD10(void);
int func_0034AD70(unsigned char *, int);
unsigned int func_0034AFA0(unsigned int *, unsigned int, int);
unsigned char *func_0034B0D0(int);
unsigned char *func_0034B130(int);
int func_0034B160(int);
void func_0034B190(unsigned char *);
void func_0034B2F0(unsigned char *);
void func_0034B430(unsigned char *);
void func_0034B470(unsigned char *);
void func_0034B490(unsigned char *);
int func_0034B5D0(unsigned char *, int, int);
int func_0034B660(int);
unsigned char *func_0034B680(unsigned char *);
int func_0034B700(unsigned char *);
int func_0034B710(unsigned char *);
unsigned int func_0034B720(unsigned char *);
int func_0034B760(void);
unsigned char *func_0034B7D0(unsigned char *);
unsigned char *func_0034B840(unsigned char *);
void func_0034B8B0(void);
void func_0034B980(void);
void func_0034B990(unsigned char *);
void func_0034B9A0(void);
void func_0034BA00(unsigned char *, int);
void func_0034BAB0(unsigned char *);
void func_0034BAE0(unsigned char *);
void func_0034BB20(unsigned char **);
int func_0034BC40(unsigned char *, unsigned int);
int func_0034BD20(void *, int);
int func_0034BD50(unsigned char *, unsigned int, unsigned int);
int func_0034BE80(void *, int, int, unsigned int);
int func_0034BEB0(unsigned char *, unsigned int, unsigned int);
int func_0034BFE0(void *, int, int, unsigned int);
int func_0034C010(void *, unsigned char *, int);
int func_0034C0D0(void *, int);
int func_0034C270(void *, int, int);
int func_0034C360(unsigned char *, unsigned char *);
int func_0034C470(unsigned char *, unsigned char *);
int func_0034C590(unsigned char *, unsigned char *);
int func_0034C690(int, int);
unsigned char *func_0034C6F0(void *, unsigned char *);
int func_0034C760(int, int);
unsigned char *func_0034C7C0(void *, unsigned char *);
int func_0034C840(int, int);
unsigned char *func_0034C8A0(void *, unsigned char *);
int func_0034C910(unsigned char *, int);
int func_0034C9E0(unsigned char *, int);
int func_0034CAB0(int, int);
unsigned char *func_0034CAE0(void *, int);
int func_0034CB10(int, int);
unsigned char *func_0034CB40(void *, int);
unsigned int func_0034CB70(void *, unsigned char *, unsigned int);
unsigned int func_0034CC40(void *, unsigned char *, unsigned int);
unsigned int func_0034CD10(void *, int, unsigned int);
unsigned int func_0034CE40(void *, unsigned int);
unsigned int func_0034CF20(void *, unsigned int, void *, unsigned int, int);
unsigned int func_0034D040(void *, unsigned int, void *, unsigned int, int);
void func_0034D180(unsigned char *);
void func_0034D280(unsigned char *);
void func_0034D2E0(unsigned char *);
void func_0034D470(unsigned char *);
void func_0034D490(unsigned char *);
void func_0034D4B0(unsigned char *);
void func_0034D4D0(unsigned char *);
void func_0034D660(unsigned char *);
void func_0034D680(unsigned char *);
void func_0034D6A0(unsigned char *);
void func_0034D6C0(unsigned char *);
void func_0034D860(unsigned char *);
void func_0034D930(unsigned char *);
int func_0034DA20(void *, unsigned char *);
void func_0034DBA0(unsigned char *);
void func_0034DCC0(unsigned char *);
void func_0034DDB0(unsigned char *);
void func_0034DE20(unsigned char *);
unsigned char *func_0034DE70(unsigned char *);
int func_0034DFB0(void);
int func_0034E060(void);
void func_0034E130(int, unsigned char *);
int func_0034E1B0(unsigned char *);
int func_0034E370(unsigned char *);
int func_0034E430(void);
int func_0034E450(void);
int func_0034E470(void);
int func_0034E490(unsigned char *);
int func_0034E5A0(unsigned char *);
int func_0034E5F0(unsigned char *);
int func_0034E6C0(unsigned char *);
int func_0034E720(unsigned char *);
unsigned char *func_0034E910(unsigned char *);
void func_0034E930(unsigned char *);
void func_0034EBA0(unsigned char *);
void func_0034EBE0(void);
int func_0034EC80(int);
unsigned char *func_0034ECA0(unsigned char *);
int func_0034ED40(unsigned char *);
void func_0034ED90(unsigned char *, unsigned char *);
#ifndef SW2E_OWN_PROTO_func_0034EDB0
int func_0034EDB0(unsigned char *);
#endif
void func_0034EE00(unsigned char *, int);
int func_0034EE50(unsigned char *);
int func_0034EE60(unsigned char *);
int func_0034EE80(unsigned char *);
void func_0034EEA0(unsigned char *);
void func_0034EEC0(unsigned char *);
void func_0034EEE0(unsigned char *, int);
unsigned int func_0034EEF0(unsigned char *);
unsigned int func_0034EF50(unsigned char *, int);
unsigned char *func_0034EF60(unsigned char *, unsigned int);
void func_0034EFA0(unsigned char *, int);
void func_0034F030(unsigned char *, unsigned int);
void func_0034F0C0(unsigned char *);
void func_0034F100(void);
int func_0034F140(unsigned char *, unsigned int);
unsigned short func_0034F270(unsigned char *, int);
unsigned char *func_0034F280(unsigned char *, int);
void func_0034F2D0(unsigned char *);
void func_0034F2E0(unsigned char *);
unsigned int func_0034F2F0(unsigned char *);
void func_0034F300(unsigned char *, unsigned char);
void func_0034F310(unsigned char *, unsigned char);
unsigned int func_0034F330(unsigned char *, unsigned char);
void func_0034F340(unsigned char *, int);
int func_0034F360(unsigned char *);
void func_0034F380(unsigned char *);
void func_0034F3A0(unsigned char *, int);
int func_0034F3B0(unsigned char *);
unsigned char *func_0034F3C0(unsigned char *);
unsigned int func_0034F3E0(unsigned char *, int);
void func_0034F3F0(unsigned char *, int);
void func_0034F440(unsigned char *);
void func_0034F480(void);
void func_0034F520(unsigned char *);
void func_0034F5A0(unsigned char *);
void func_0034F660(unsigned char *);
void func_0034F730(unsigned char *);
void func_0034FCA0(unsigned char *);
void func_0034FD20(unsigned char *);
void func_0034FD80(unsigned char *);
void func_0034FDD0(void);
void func_0034FDF0(unsigned char *);
void func_0034FE40(unsigned char *);
void func_0034FE90(void);
int func_0034FFC0(unsigned char *, unsigned int);
int func_0034FFE0(unsigned char *, int);
int func_00350090(unsigned char *);
unsigned int func_00350130(unsigned char *);
unsigned char *func_003502B0(unsigned char *, unsigned int);
void func_00350410(unsigned char *);
void func_00350470(unsigned char *, unsigned char *);
void func_00350610(unsigned char *);
void func_003506E0(unsigned char *);
int func_00350750(unsigned char *);
void func_00350820(unsigned char *);
void func_00350850(unsigned char *);
void func_003508B0(unsigned char *);
void func_00350900(unsigned char *);
unsigned char *func_00350950(unsigned char *, int);
unsigned char *func_00350A30(unsigned char *, int);
unsigned char *func_00350AE0(unsigned char *);
void func_00350CE0(unsigned char *, unsigned char *);
void func_00350EC0(unsigned char *);
int func_00350F80(unsigned char *, int);
void func_00350FE0(unsigned char *);
void func_00351070(unsigned char *);
void func_00351130(unsigned char *);
void func_00351270(unsigned char *);
void func_00351310(unsigned char *);
void func_00351480(unsigned char *);
void func_00351660(unsigned char *);
void func_003516B0(void);
void func_003516D0(void);
void func_00351770(void);
void func_003517F0(void);
void func_00351870(void);
void func_003518A0(void);
void func_00351910(unsigned char *);
void func_00351960(void);
unsigned int func_003519E0(void);
unsigned char *func_003519F0(unsigned char *, int);
void func_00351BF0(unsigned char *);
int func_00351DD0(unsigned char *, unsigned int *);
int func_00351EE0(unsigned char *);
int func_00351F00(unsigned char *);
void func_00351F80(unsigned char *, unsigned int *, int);
void func_00352060(unsigned char *);
void func_00352100(void);
int func_003521B0(unsigned char *, int);
int func_00352240(unsigned char *, int);
int func_003522F0(unsigned char *, int);
int func_00352380(unsigned char *, void *);
int func_00352470(unsigned char *, void *, int);
short *func_00352580(short *, int);
short *func_003525C0(short *, int, int);
unsigned char *func_00352610(short *, int);
unsigned char *func_00352650(short *, int, int);
unsigned int func_00352690(unsigned char *, int);
int func_00352780(unsigned char *, int);
unsigned int func_003527A0(unsigned char *, int);
int func_00352850(unsigned char *, int);
unsigned int func_00352930(unsigned char *, unsigned char *);
unsigned int func_00352990(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
unsigned int func_00352B00(unsigned char *, int);
int func_00352B50(unsigned char *, int);
int func_00352BB0(unsigned char *);
int func_00352C20(unsigned char *);
int func_00352C40(unsigned char *);
int func_00352CA0(unsigned char *);
void func_00352D10(unsigned char *, float *);
int func_00352D90(unsigned char *, unsigned char *);
int func_00352EF0(unsigned char *, unsigned char *);
unsigned int func_00352F20(unsigned char *, unsigned int *, unsigned int);
int func_00352F50(unsigned char *, unsigned char *);
unsigned int func_00352F80(unsigned char *, unsigned int *, unsigned int);
int func_00352FB0(unsigned char *, int);
unsigned int func_00352FE0(int, unsigned int *, unsigned int);
int func_00353010(unsigned char *, int);
unsigned int func_00353060(int, unsigned int *, unsigned int);
void func_00353090(int, int, void *);
void func_00353130(int, void *);
int func_003531F0(int);
unsigned char *func_00353280(unsigned char *);
unsigned int func_00353390(unsigned char *);
unsigned int func_003533B0(unsigned char *, unsigned int);
unsigned char *func_00353400(unsigned char *, unsigned int);
void func_00353430(unsigned char *, int);
int func_00353460(unsigned char *);
void func_00353480(unsigned char *);
void func_003535B0(unsigned char *);
void func_003535D0(void);
void func_00353760(unsigned char *);
void func_00353850(unsigned int, unsigned int, unsigned int, unsigned int);
void func_003538F0(void);
#ifndef SW2E_OWN_PROTO_func_00353920
int func_00353920(unsigned char *, unsigned int);
#endif
int func_00353990(unsigned char *);
int func_003539D0(unsigned char *, int);
int func_00353A10(unsigned char *);
int func_00353A50(unsigned char *);
void func_00353B70(void);
void func_00353C00(void);
void func_00353F30(void);
void func_00354080(void);
void func_003541B0(void);
void func_003542B0(void);
void func_003543D0(void);
void func_003544F0(void);
void func_00354500(void);
void func_00354560(void);
void func_00354580(unsigned char *);
void func_00354600(unsigned char *);
void func_00354620(void *, unsigned char *, unsigned char *, int, unsigned int);
void func_003546C0(void *, unsigned char *, unsigned char *, int, unsigned int);
void func_00354760(void *, unsigned char *, unsigned char *, unsigned int, unsigned char *, int, unsigned int);
void func_00354990(void);
void func_00354B20(void);
void func_00354C70(void);
void func_00354E30(int *, unsigned int);
void func_00354EF0(void);
void func_00354F40(void);
void func_00354FC0(void);
void func_00355000(void);
void func_00355130(void);
void func_00355270(void);
void func_00355370(void);
void func_00355410(void);
void func_00355490(void);
void func_003554D0(void);
void func_00355510(void);
unsigned int func_003555C0(void *, int, int);
int func_00355690(unsigned char *);
int func_003557C0(unsigned char *, int);
int func_003558F0(unsigned char *, unsigned int, void *);
int func_003559B0(unsigned char *, unsigned char *, int);
void func_00355B30(unsigned char *, float *, int);
void func_00355BD0(unsigned char *, float *, int);
unsigned int func_00355C20(unsigned char *, unsigned char *);
int func_00355D00(unsigned char *);
void func_00355D60(float *, unsigned char *, int);
#endif

#ifndef SW2E_FILE_EMP_FLD_GROUP_C
#ifndef SW2E_OWN_PROTO_func_00338410
unsigned char *func_00338410(unsigned int);
#endif
void func_00338450(void);
int func_00338500(unsigned char **, int);
int func_003385E0(unsigned char **, unsigned int, unsigned int);
int func_003386D0(unsigned char **, unsigned int, unsigned int);
int func_003387C0(unsigned char **, unsigned int, unsigned int);
void func_00338880(unsigned char **);
void func_003388F0(unsigned char **);
int func_00338960(unsigned char **);
void func_00338970(unsigned char **);
void func_00338A00(unsigned char **);
int func_00338A80(unsigned char **);
void func_00338B20(unsigned char **);
unsigned char **func_00338BA0(unsigned char **);
unsigned int func_00338C20(unsigned char **);
void func_00338C80(unsigned char **, unsigned char **);
void func_00338DB0(unsigned char **);
void func_00338E20(unsigned char **);
void func_00338E90(unsigned char *);
void func_00338F50(void);
void func_00338F80(void);
void func_00339020(void);
void func_003393B0(void);
void func_00339470(void);
void func_003394D0(void);
void func_00339760(void);
void func_00339910(void);
void func_00339920(unsigned char **);
int func_00339D30(unsigned char **);
void func_00339DF0(unsigned char **);
void func_00339FC0(unsigned char **);
void func_0033A2B0(unsigned char **);
void func_0033A670(unsigned char **);
void func_0033A810(unsigned char **);
void func_0033AA60(unsigned char **);
void func_0033ABC0(unsigned char **);
void func_0033AD60(unsigned char **);
void func_0033AD80(unsigned char **);
void func_0033ADA0(unsigned char **);
void func_0033ADC0(unsigned char **);
void func_0033AF20(unsigned char **);
void func_0033AFB0(void);
int func_0033B030(int);
int func_0033B050(unsigned char **);
int func_0033B090(unsigned char **);
int func_0033B0B0(unsigned char **);
int func_0033B140(unsigned char **);
int func_0033B150(unsigned char **);
int func_0033B1E0(unsigned char **);
int func_0033B240(unsigned char **);
int func_0033B320(unsigned char **);
int func_0033B3B0(unsigned char **);
int func_0033B440(unsigned char **);
int func_0033B4E0(unsigned char **);
int func_0033B580(unsigned char **);
int func_0033B5E0(unsigned char **);
int func_0033B630(unsigned char **);
int func_0033B690(unsigned char **);
int func_0033B6E0(unsigned char **);
unsigned char *func_0033B700(unsigned char **);
unsigned char *func_0033B730(unsigned char **);
unsigned int func_0033B740(unsigned char **);
#ifndef SW2E_OWN_PROTO_func_0033B7B0
int func_0033B7B0(unsigned char **);
#endif
unsigned char *func_0033B860(unsigned char **);
int func_0033B890(unsigned char **);
int func_0033B8D0(unsigned char **);
int func_0033B920(unsigned char **, int);
unsigned char func_0033B970(unsigned char **);
int func_0033B9F0(unsigned char **);
int func_0033BA60(unsigned char **);
#ifndef SW2E_OWN_PROTO_func_0033BA90
int func_0033BA90(unsigned char **);
#endif
int func_0033BBD0(unsigned char **, unsigned char **);
int func_0033BBF0(unsigned char **, unsigned char **);
int func_0033BC10(unsigned char **, unsigned char **);
int func_0033BC30(int, int);
int func_0033BCF0(unsigned char **, unsigned char **);
int func_0033BD10(unsigned char **);
int func_0033BD60(unsigned char **);
void func_0033BDC0(unsigned char **, int);
void func_0033BE80(unsigned int, int, int);
unsigned int func_0033BFD0(unsigned char **);
unsigned int func_0033BFE0(unsigned char **);
int func_0033BFF0(int);
int func_0033C060(int);
int func_0033C0A0(int);
int func_0033C0D0(int);
int func_0033C100(int);
int func_0033C130(int);
int func_0033C160(unsigned char **);
unsigned char **func_0033C1E0(unsigned char **);
int func_0033C290(unsigned char **, unsigned char *);
int func_0033C320(unsigned char **);
unsigned char **func_0033C3A0(unsigned char **);
int func_0033C450(unsigned char **, unsigned char *);
int func_0033C4E0(unsigned char **);
unsigned char **func_0033C560(unsigned char **);
int func_0033C610(unsigned char **, unsigned char *);
int func_0033C6A0(unsigned char **);
int func_0033C880(unsigned int, unsigned int, unsigned int);
int func_0033CA20(int, unsigned int);
int func_0033CA60(int, unsigned int);
int func_0033CAA0(unsigned char **, unsigned int);
int func_0033CAF0(unsigned char **, unsigned char **);
int func_0033CB20(unsigned char **, int);
int func_0033CB60(unsigned char **, int);
int func_0033CBC0(unsigned char **, int);
int func_0033CC20(unsigned char **, unsigned char **);
int func_0033CC80(unsigned char **, unsigned int);
int func_0033CD20(unsigned char **, unsigned char *);
int func_0033CD90(unsigned char **);
int func_0033CEA0(unsigned char **, unsigned char);
int func_0033CED0(unsigned char **);
#ifndef SW2E_OWN_PROTO_func_0033D050
unsigned short func_0033D050(unsigned char **, unsigned char **);
#endif
unsigned char **func_0033D0B0(unsigned char **);
int func_0033D150(unsigned char **);
int func_0033D230(unsigned char **);
unsigned char *func_0033D270(unsigned char **, int);
int func_0033D2C0(unsigned char **);
void func_0033D440(unsigned char **);
int func_0033D4D0(unsigned char **);
void func_0033D600(unsigned char **);
int func_0033D690(unsigned char **);
void func_0033D750(unsigned char **);
void func_0033D920(unsigned char *, int, int);
void func_0033DA00(unsigned char **);
void func_0033DAB0(unsigned char **);
void func_0033DCA0(unsigned char **, unsigned char *);
void func_0033DDC0(unsigned char **, unsigned char *);
void func_0033DF10(unsigned char **, unsigned int);
int func_0033E080(unsigned int, int);
void func_0033E1E0(unsigned char *);
void func_0033E290(int, int);
int func_0033E400(unsigned char **, int, int);
int func_0033E460(void);
void func_0033E820(void);
void func_0033E850(unsigned char **, unsigned char **);
int func_0033E970(void);
int func_0033EA80(unsigned char **);
int func_0033EB10(unsigned char **);
int func_0033EB50(unsigned char **);
int func_0033EBF0(unsigned char **);
int func_0033ECC0(unsigned char **);
int func_0033ED10(int);
void func_0033EDC0(unsigned char **);
unsigned int func_0033EF10(unsigned int);
int func_0033EF20(int, int);
int func_0033EF40(int, int);
int func_0033EF50(int, int);
int func_0033EF60(int, int);
unsigned char **func_0033EF80(unsigned int);
unsigned char **func_0033EFD0(int, int);
unsigned char **func_0033F020(int, int);
unsigned char **func_0033F070(unsigned int, unsigned int);
unsigned char **func_0033F0C0(int, int);
unsigned char **func_0033F110(int);
unsigned char **func_0033F1A0(unsigned char *);
int func_0033F350(unsigned char **, unsigned int, unsigned int);
unsigned int func_0033F430(unsigned int, unsigned int, unsigned int *, unsigned int);
int func_0033F470(unsigned char **, unsigned int, unsigned int);
unsigned int func_0033F4D0(int, unsigned int, unsigned int *, unsigned int);
int func_0033F530(unsigned char **, unsigned int);
unsigned int func_0033F580(unsigned int, unsigned int *, unsigned int);
int func_0033F5B0(unsigned char **, unsigned int);
unsigned int func_0033F600(unsigned int, unsigned int *, unsigned int);
int func_0033F630(unsigned char **, unsigned int, unsigned int);
unsigned int func_0033F790(unsigned int, unsigned int, unsigned int, unsigned int *, unsigned int);
unsigned int func_0033F7D0(unsigned int, unsigned int);
unsigned int func_0033F7F0(int, unsigned int);
unsigned int func_0033F810(unsigned int, unsigned int, unsigned int);
int func_0033F830(unsigned int, unsigned int, unsigned int);
unsigned char **func_0033F860(unsigned int, unsigned int, int);
int func_0033F9D0(unsigned char **);
int func_0033F9E0(unsigned char **, unsigned int);
int func_0033FA70(unsigned char **, unsigned int);
int func_0033FBA0(unsigned char **, unsigned int);
int func_0033FC30(unsigned char **, unsigned int);
int func_0033FD60(unsigned char **, unsigned int);
int func_0033FE20(unsigned char **, unsigned int);
int func_0033FF50(unsigned char **, unsigned int);
int func_00340010(unsigned char **, unsigned int);
int func_003400B0(unsigned char **, unsigned int);
int func_003401B0(unsigned char **, unsigned int);
int func_003401F0(unsigned char **, unsigned int);
int func_00340230(unsigned char **, unsigned int);
int func_00340270(unsigned char **, unsigned int);
int func_00340360(unsigned char **, unsigned int);
int func_003403A0(unsigned char **, unsigned int);
int func_00340550(unsigned char **, unsigned int);
int func_00340590(unsigned char **);
int func_00340710(unsigned char **);
int func_00340860(unsigned char **);
int func_003408F0(void);
int func_00340900(unsigned char **);
int func_00340AA0(unsigned char **);
int func_00340BF0(unsigned char **);
int func_00340C80(void);
int func_00340C90(unsigned char **);
int func_00340DA0(unsigned char **);
int func_00340F00(unsigned char **);
int func_00340F90(unsigned char **);
int func_003410C0(unsigned char **, int);
int func_00341270(unsigned char **);
int func_00341400(unsigned char **);
int func_003414F0(unsigned char **);
int func_00341680(unsigned char **);
int func_00341860(unsigned char **);
unsigned int func_00341A20(unsigned char **, unsigned char ***, unsigned int);
int func_00341BD0(unsigned char **);
void func_00341DA0(unsigned char **);
void func_00341E60(unsigned char **);
void func_00341FA0(unsigned char **);
int func_00342010(unsigned char **);
int func_00342080(unsigned char **);
int func_003420F0(unsigned char **);
int func_00342160(unsigned char **);
void func_003421E0(unsigned char **);
void func_003422B0(unsigned char **);
int func_003422F0(unsigned char **);
int func_00342350(unsigned char **);
int func_00342440(unsigned char **);
int func_00342560(unsigned char **);
int func_00342680(unsigned char **);
int func_00342900(unsigned char **);
int func_003429A0(unsigned char **);
int func_00342AB0(unsigned char **);
int func_00342C60(unsigned char **);
int func_00342D80(unsigned char **);
int func_00342E90(unsigned char **, unsigned int, int, int);
int func_00342F90(unsigned char **);
int func_00343010(unsigned char **);
void func_003430E0(unsigned char **);
int func_003431C0(unsigned char **);
int func_00343360(unsigned char **);
int func_00343910(unsigned char **);
int func_00343A60(unsigned char **);
int func_00343BB0(unsigned char **);
int func_00343CE0(unsigned char **);
void func_00343EA0(unsigned char **);
int func_00343FA0(unsigned char **);
int func_00344060(unsigned char **);
int func_00344120(unsigned char **);
int func_003441E0(unsigned char **);
int func_003442A0(unsigned char **);
void func_00344330(unsigned char **);
int func_00344410(unsigned char **);
void func_003444F0(unsigned char **, unsigned int);
void func_00344600(unsigned char **);
int func_00344690(unsigned char **);
void func_00344830(unsigned char **);
int func_003448E0(unsigned char **);
int func_00344AC0(unsigned char **);
int func_00344BA0(unsigned char **);
int func_00344CB0(unsigned char **);
int func_00344ED0(unsigned char **);
int func_00344FB0(unsigned char **);
int func_00345090(unsigned char **);
void func_00345130(unsigned char **);
int func_00345210(unsigned char **);
int func_00345240(unsigned char **);
int func_003452B0(unsigned char **);
int func_00345320(unsigned char **);
int func_00345390(unsigned char **);
int func_00345400(unsigned char **);
int func_00345470(unsigned char **);
int func_00345510(unsigned char **);
int func_00345580(unsigned char **);
int func_003455B0(unsigned char **);
int func_00345610(unsigned char **);
int func_00345690(unsigned char **);
void func_003456F0(unsigned char **);
int func_003457B0(unsigned char **);
void func_00345830(unsigned char **, unsigned int);
void func_00345900(unsigned char **);
void func_00345990(unsigned char **, int);
void func_00345A20(unsigned char **, unsigned char **);
void func_00345B20(unsigned char **);
void func_00345B60(unsigned char **);
void func_00345BA0(unsigned char **);
void func_00345BE0(unsigned char **);
void func_00345C20(unsigned char **);
void func_00345C60(unsigned char **);
void func_00345CA0(unsigned char **);
void func_00345CE0(unsigned char **);
void func_00345D20(unsigned char **);
void func_00345D60(unsigned char **);
void func_00345F50(unsigned char **);
void func_00345FA0(unsigned char **);
int func_00346040(unsigned char **);
void func_003460B0(unsigned char **);
int func_00346280(unsigned char **);
int func_00346570(unsigned char **);
int func_00346880(unsigned char **);
int func_00346B70(unsigned char **);
int func_00346E90(unsigned char **);
int func_00346FE0(unsigned char **);
int func_003470D0(unsigned char **);
int func_00347230(unsigned char **);
int func_003473D0(unsigned char **);
void func_003475C0(unsigned char **);
void func_00347620(unsigned char **);
void func_00347630(unsigned char **);
void func_00347700(void);
void func_00347790(void);
int func_00347800(unsigned char **, unsigned int);
int func_00347820(unsigned char **, unsigned int);
int func_00347840(unsigned char **, unsigned int);
int func_00347860(unsigned char **, unsigned int);
int func_00347880(unsigned char **, int, int);
int func_003478A0(unsigned char **);
int func_003478C0(unsigned char **, int, int);
int func_003478E0(unsigned char **);
unsigned char *func_00347950(int);
unsigned char *func_00347980(unsigned char *);
void func_00347A00(void);
void func_00347AC0(void);
void func_00347E70(int);
void func_00347F20(unsigned char *, unsigned char *, unsigned int, unsigned int);
unsigned int func_0034A5B0(unsigned char *);
unsigned int func_0034A5F0(unsigned char *);
#endif

#ifndef SW2E_FILE_EMP_FLD_MAIN_C
#ifndef SW2E_OWN_PROTO_func_0035D560
int func_0035D560(int, int);
#endif
int func_0035D570(int, int);
int func_0035D5A0(int);
int func_0035D5B0(int);
int func_0035D5E0(int);
void func_0035D660(void);
unsigned int func_0035D6E0(int);
unsigned int func_0035D730(int);
unsigned int func_0035D780(int);
unsigned int func_0035D7F0(int);
int func_0035D860(unsigned char **);
void func_0035D8E0(void);
void func_0035D9E0(void);
void func_0035DAA0(void);
unsigned int func_0035DAE0(void);
unsigned char *func_0035DAF0(int, int);
#ifndef SW2E_OWN_PROTO_func_0035DB20
unsigned char func_0035DB20(int, int);
#endif
unsigned int func_0035DB50(void *, int);
unsigned int func_0035DBD0(void *, int, int);
unsigned short func_0035DC70(int);
unsigned short func_0035DCB0(int);
unsigned char *func_0035DCD0(int);
unsigned char **func_0035DD10(int);
int func_0035DD60(int, int);
unsigned int func_0035DE00(int);
unsigned char *func_0035DEC0(int, int);
void func_0035DEE0(unsigned int, int, int);
void func_0035E010(void);
void func_0035E0D0(void);
void func_0035E0E0(void);
void func_0035E190(unsigned int);
void func_0035E1D0(unsigned int);
void func_0035E210(unsigned int);
void func_0035E290(unsigned int);
int func_0035E2D0(unsigned int);
int func_0035E370(unsigned int, void *, unsigned int, int);
int func_0035E480(unsigned int);
int func_0035E4E0(unsigned int);
int func_0035E550(unsigned int);
int func_0035E5C0(unsigned int);
int func_0035E900(unsigned int);
#endif

#ifndef SW2E_FILE_EMP_FLD_STATE_C
unsigned char *func_0035E9C0(int);
int func_0035EA40(int);
int func_0035EA60(int);
int func_0035EA80(int);
int func_0035EAA0(int);
int func_0035EAC0(int);
int func_0035EAE0(int, int, int);
int func_0035EB10(int, int, int);
int func_0035EB40(int, int);
int func_0035EB70(int, int);
int func_0035EBA0(int, int, int);
int func_0035EBD0(int, int, int);
unsigned int func_0035EC00(int, int);
int func_0035ECF0(int, int);
void func_0035ED20(void);
void func_0035ED90(void);
void func_0035EDB0(void);
void func_0035F020(void);
void func_0035F030(void);
int func_0035F060(int);
void func_0035F0A0(int);
unsigned int func_0035F0C0(void);
void func_0035F0E0(int);
unsigned int func_0035F100(void);
void func_0035F120(unsigned int);
unsigned int func_0035F170(void);
int func_0035F190(int);
void func_0035F1D0(int, int);
unsigned int func_0035F200(int);
void func_0035F230(unsigned int, int);
void func_0035F280(unsigned int, int);
int func_0035F2D0(unsigned int);
void func_0035F310(int, int);
unsigned int func_0035F340(int);
void func_0035F370(int);
void func_0035F3A0(unsigned char);
int func_0035F3D0(unsigned char);
void func_0035F400(int);
unsigned int func_0035F420(void);
int func_0035F440(void);
void func_0035F480(unsigned int, int);
unsigned int func_0035F4B0(unsigned int);
void func_0035F4F0(unsigned int, int);
unsigned int func_0035F520(unsigned int);
void func_0035F560(unsigned int, int);
unsigned int func_0035F590(unsigned int);
int func_0035F5D0(int);
void func_0035F610(int, int);
unsigned int func_0035F640(int);
void func_0035F670(int, int, unsigned int);
unsigned int func_0035F6B0(int, int);
void func_0035F6F0(int, int);
void func_0035F740(int, unsigned int);
unsigned int func_0035F780(int);
void func_0035F7B0(int, int);
void func_0035F820(int);
unsigned int func_0035F840(void);
void func_0035F860(unsigned char *);
void func_0035F890(void);
void func_0035F8D0(void);
void func_0035F920(void);
void func_0035F9B0(void);
void func_0035FB70(void);
void func_0035FC70(void);
void func_0035FCD0(void);
void func_0035FCF0(void);
void func_0035FD10(void);
void func_0035FD60(void);
void func_0035FE60(void);
void func_0035FE70(void);
void func_0035FFC0(void);
void func_00360010(void);
void func_00360090(void);
void func_003600F0(void);
void func_00360100(void);
void func_00360170(void);
unsigned int func_003601B0(unsigned int);
void func_00360300(void);
void func_00360400(void);
int func_003604B0(unsigned int);
void func_003604E0(void);
void func_003605D0(void);
void func_003605E0(void);
void func_00360700(void);
int func_003607F0(void);
int func_003608D0(void);
int func_00360A00(void);
int func_00360AA0(void);
void func_00360B00(void);
void func_00360B90(void);
int func_00360C00(void);
void func_00360E80(void);
int func_00360E90(void);
int func_00360F60(unsigned char **);
int func_00361080(void);
void func_00361240(void);
void func_00361310(void);
unsigned int func_00361430(unsigned int, unsigned short *, unsigned int);
int func_00361540(unsigned int);
int func_003615C0(unsigned int);
void func_00361640(void);
int func_00361C30(int);
int func_00361CE0(int);
#ifndef SW2E_OWN_PROTO_func_00361D40
int func_00361D40(int);
#endif
#ifndef SW2E_OWN_PROTO_func_00361E20
int func_00361E20(int);
#endif
int func_00361E90(void);
int func_00361F50(void);
void func_00361FB0(unsigned int, unsigned int);
void func_00362020(unsigned int, int);
void func_003620B0(int, int, int);
unsigned int func_003620E0(int, int);
void func_00362110(int, int, int);
int func_00362160(int, int);
void func_003621B0(int, int, unsigned int);
unsigned int func_003621F0(int, int);
void func_00362220(int, int, unsigned int);
unsigned int func_00362260(int, int);
int func_00362290(int);
void func_003622F0(int, int);
unsigned int func_00362320(int);
void func_00362350(int);
unsigned int func_00362370(void);
void func_00362390(int);
unsigned int func_003623B0(void);
void func_003623E0(int);
unsigned int func_00362490(void);
#ifndef SW2E_OWN_PROTO_func_00362550
void func_00362550(int);
#endif
unsigned int func_00362570(void);
void func_00362590(int);
unsigned int func_003625B0(void);
void func_003625D0(int, int, int);
unsigned int func_00362600(int, int);
void func_00362630(int, int);
unsigned int func_00362660(int);
void func_00362690(int, int, int, int);
int func_00362730(unsigned int, unsigned int);
void func_003627C0(int);
int func_00362810(void);
void func_00362840(unsigned int, unsigned int, int);
int func_003628D0(unsigned int, unsigned int);
unsigned int func_00362930(unsigned int);
void func_00362990(unsigned int, unsigned int);
unsigned int func_003629E0(unsigned int);
char *func_00362A20(unsigned int);
void func_00362AD0(unsigned int);
void func_00362B00(unsigned int);
void func_00362B40(void);
int func_00362B60(unsigned int);
void func_00362B90(int);
unsigned int func_00362BB0(void);
void func_00362BD0(int, int, int);
unsigned int func_00362C10(int, int);
void func_00362C50(int, int);
unsigned int func_00362C80(int);
void func_00362CB0(int, int);
unsigned int func_00362CE0(int);
int func_00362D10(int, int);
int func_00362D70(int);
void func_00362DF0(unsigned char *);
void func_00362E20(void);
void func_00362E70(int, unsigned int, int);
int func_00362ED0(int);
int func_00362F40(int, unsigned int);
void func_00362F60(void);
void func_003630C0(void);
int func_00363250(void);
int func_00363310(void);
void func_00363460(void);
void func_003634B0(void);
void func_003635A0(void);
int func_003635F0(void);
unsigned int func_00363620(int);
unsigned int func_00363690(int, int);
int func_003636F0(int);
int func_00363720(int);
int func_00363770(int, int);
int func_003637D0(int, int);
int func_00363800(int, unsigned int);
unsigned int func_003638A0(void);
void func_003638D0(void);
int func_003639E0(int, int);
int func_00363A50(int);
int func_00363AC0(int, int);
int func_00363B30(int);
unsigned int func_00363B90(void);
int func_00363BC0(int);
int func_00363C40(int, int);
void func_00363CE0(void);
void func_00363D20(void);
void func_00363E20(void);
int func_00363E50(void);
unsigned int func_00363EA0(int);
void func_00364020(int);
void func_00364050(void);
void func_00364080(void);
void func_00364180(void);
int func_00364220(int, unsigned int *);
int func_00364330(int);
int func_00364410(void);
unsigned int func_003645B0(unsigned int);
int func_003646A0(unsigned int *, int);
unsigned int func_003648C0(unsigned int *, unsigned int, unsigned int, unsigned int);
void func_00364BF0(void);
void func_00364C30(void);
void func_00364C90(void);
void func_00364E00(void);
#endif

#ifndef SW2E_FILE_EMP_FORCE_C
int func_002F8B20(unsigned int, unsigned int);
int func_002F8B60(unsigned int, unsigned int);
void func_002F8C80(void);
int func_002F8CB0(int);
void func_002F8D20(int);
char *func_002F8DB0(int);
char *func_002F8DE0(int);
#ifndef SW2E_OWN_PROTO_func_002F8E50
unsigned short func_002F8E50(int);
#endif
void func_002F8E80(int, int);
unsigned int func_002F8F20(int);
unsigned int func_002F8F90(int, unsigned int);
int func_002F9060(unsigned int);
void func_002F9130(int, int);
int func_002F9190(int);
void func_002F91C0(int, int);
int func_002F9260(unsigned int);
int func_002F92D0(int, int, int);
unsigned int func_002F9390(int, int);
void func_002F9410(int, int, int);
int func_002F9480(int, int);
void func_002F94C0(int, unsigned short);
int func_002F9550(unsigned int);
#ifndef SW2E_OWN_PROTO_func_002F95C0
short func_002F95C0(int);
#endif
int func_002F9620(unsigned int);
int func_002F9690(int, int *);
int func_002F9730(int, int, int);
short func_002F9820(int);
short func_002F9890(int);
void func_002F9900(unsigned int, int);
int func_002F9990(unsigned int);
void func_002F9A00(unsigned int, int);
int func_002F9A90(unsigned int);
int func_002F9B00(int, int, int, int);
unsigned int func_002F9C90(int, int);
unsigned int func_002F9D50(int, int);
void func_002F9E10(unsigned int, int);
int func_002F9EA0(unsigned int);
int func_002F9F10(int);
int func_002F9F20(int);
void func_002F9F40(int, int);
int func_002FA060(unsigned int);
void func_002FA0D0(unsigned int, int);
int func_002FA160(unsigned int);
int func_002FA1D0(unsigned int);
int func_002FA1F0(int);
int func_002FA210(int);
void func_002FA220(int, int);
int func_002FA390(unsigned int);
void func_002FA400(unsigned int, int);
int func_002FA490(unsigned int);
void func_002FA500(int, int);
int func_002FA5A0(unsigned int);
void func_002FA610(int, int);
int func_002FA6B0(unsigned int);
void func_002FA720(unsigned int, int);
int func_002FA790(unsigned int);
void func_002FA800(unsigned int, int);
int func_002FA870(unsigned int);
void func_002FA8E0(unsigned int, int);
int func_002FA970(unsigned int);
int func_002FA9E0(int, int);
#ifndef SW2E_OWN_PROTO_func_002FAA50
void func_002FAA50(int, int, unsigned char);
#endif
int func_002FAAD0(unsigned int);
void func_002FAB40(int, int);
int func_002FABC0(int);
int func_002FAD20(unsigned int);
int func_002FAD90(int);
void func_002FAEA0(int, int, int, int);
void func_002FAF30(int, int);
int func_002FAFA0(int, int);
void func_002FAFC0(int);
int func_002FB040(int, int *);
int func_002FB100(int);
int func_002FB120(int);
int func_002FB1A0(int);
int func_002FB220(int);
int func_002FB2A0(int);
int func_002FB2D0(int);
int func_002FB320(int, int *);
int func_002FB3B0(int);
int func_002FB430(int);
int func_002FB470(int);
int func_002FB500(int, int);
int func_002FB5A0(int, int *);
int func_002FB6D0(int);
int func_002FB6F0(int);
void func_002FB7C0(int);
int func_002FB8B0(void);
int func_002FB910(void);
int func_002FB9D0(int);
int func_002FBA40(int);
int func_002FBAC0(int *);
int func_002FBC90(int, int);
int func_002FBD60(int);
int func_002FBD80(int);
int func_002FBDA0(int);
int func_002FBDC0(int);
int func_002FBDE0(int);
int func_002FBE00(int);
int func_002FBE20(int);
int func_002FBE40(int);
int func_002FBE60(int);
int func_002FBE80(int);
int func_002FBEA0(int);
int func_002FBEC0(int);
int func_002FBEE0(int);
int func_002FBF00(int);
int func_002FBF20(int, int, int *);
int func_002FC000(int);
int func_002FC0C0(int, int);
#endif

#ifndef SW2E_FILE_EMP_GAME_STATE_C
void func_00327710(int);
void func_00327750(int);
void func_00327780(int);
unsigned int func_00327820(void);
void func_00327830(int);
unsigned int func_00327870(void);
void func_00327880(int);
int func_003278B0(void);
void func_003278D0(int);
int func_00327900(void);
void func_00327920(int);
int func_00327950(void);
void func_00327970(int);
int func_003279B0(void);
void func_003279D0(int);
int func_00327A10(void);
void func_00327A30(int);
int func_00327A60(void);
void func_00327A80(int, int);
unsigned int func_00327AE0(int);
int func_00327B10(int);
#ifndef SW2E_OWN_PROTO_func_00327B70
int func_00327B70(int);
#endif
void func_00327BD0(int);
#ifndef SW2E_OWN_PROTO_func_00327C00
unsigned int func_00327C00(void);
#endif
void func_00327C10(int);
unsigned int func_00327C40(void);
void func_00327C50(unsigned int);
unsigned int func_00327C70(void);
int func_00327C80(void);
int func_00327CC0(void);
void func_00327CF0(int);
unsigned int func_00327D50(void);
int func_00327D60(void);
void func_00327DC0(int);
void func_00327DF0(int);
unsigned int func_00327E20(void);
void func_00327E30(int);
#ifndef SW2E_OWN_PROTO_func_00327E50
unsigned int func_00327E50(void);
#endif
void func_00327E60(int);
#ifndef SW2E_OWN_PROTO_func_00327E90
int func_00327E90(void);
#endif
void func_00327EA0(int);
void func_00327F00(int);
unsigned int func_00327F60(void);
void func_00327F70(int);
unsigned int func_00327FD0(void);
void func_00327FE0(int);
unsigned int func_00328040(void);
void func_00328050(int);
unsigned int func_003280B0(void);
void func_003280C0(int);
unsigned int func_003280E0(void);
void func_003281F0(int);
unsigned int func_00328230(void);
void func_00328240(char);
unsigned int func_00328270(void);
void func_00328290(char);
unsigned int func_003282C0(void);
void func_003282E0(void);
void func_003282F0(int, int);
unsigned int func_00328330(int);
void func_00328360(int);
void func_003283D0(int);
void func_00328440(int);
int func_00328570(void);
#ifndef SW2E_OWN_PROTO_func_003285D0
int func_003285D0(int);
#endif
void func_00328600(int, int);
unsigned int func_00328640(int);
void func_00328670(int);
void func_003286E0(int);
void func_00328750(int);
int func_00328780(int);
int func_003287B0(int);
int func_00328800(int);
int func_00328970(void);
int func_003289D0(void);
void func_00328A00(int, int);
int func_00328A60(int);
void func_00328AA0(int, int);
unsigned int func_00328B00(int);
unsigned char *func_00328B30(int);
void func_00328BA0(int, int);
int func_00328C00(int);
int func_00328C40(int, int);
int func_00328C80(int, int);
void func_00328CB0(void);
void func_00328E70(void);
int func_00329370(int);
int func_003293C0(void);
void func_00329400(void);
void func_00329450(int, int);
unsigned int func_003294A0(int);
void func_00329590(void);
void func_003295A0(int);
void func_003295F0(int, unsigned int);
unsigned int func_00329680(int);
int func_003296C0(int);
int func_003296F0(void);
void func_00329740(void);
unsigned int func_00329790(void);
void func_003297A0(int);
unsigned int func_003297D0(void);
void func_003297E0(int);
unsigned int func_00329810(void);
void func_00329820(int);
unsigned char *func_00329850(void);
unsigned char *func_00329860(void);
unsigned int func_00329870(void);
void func_00329880(unsigned char);
unsigned char *func_00329890(void);
void func_003298A0(int *);
#endif

#ifndef SW2E_FILE_EMP_HIST_EVENT_C
void func_003E8940(void);
int func_003E8980(float);
void func_003E89A0(void);
void func_003E95D0(void);
void func_003E9600(void);
int func_003E9630(void);
void func_003E9690(void);
void func_003E96B0(void);
int func_003E96E0(void);
void func_003E9700(int);
int func_003E9730(void);
void func_003E9750(int);
int func_003E9780(void);
void func_003E97A0(int);
void func_003E97D0(unsigned char);
int func_003E99C0(void);
void func_003E99F0(void);
void func_003E9A50(void);
void func_003E9AE0(void);
int func_003E9B80(void);
int func_003E9DC0(void);
void func_003E9DF0(void);
void func_003E9E50(void);
void func_003E9EE0(void);
int func_003E9F80(void);
int *func_003EA000(void);
void func_003EA010(void);
int func_003EA030(int);
int func_003EA080(void);
int func_003EA0A0(void);
int func_003EA0C0(void);
int func_003EA0E0(void);
int func_003EA100(void);
int func_003EA120(void);
int func_003EA140(void);
int func_003EA160(void);
int func_003EA180(void);
int func_003EA1A0(void);
void func_003EA1C0(int);
void func_003EA310(int);
void func_003EA330(int);
int func_003EA350(int);
void func_003EAEF0(void);
void func_003EAF40(void);
void func_003EB0C0(void);
void func_003EB0E0(void);
int func_003EB120(void);
int func_003EB380(void);
void func_003EB3C0(void);
void func_003EB470(void);
void func_003EB500(void);
int func_003EB5D0(void);
int func_003EB840(void);
void func_003EB940(void);
int func_003EBAA0(void);
void func_003EBD70(void);
void func_003EBDD0(void);
int func_003EC0B0(void);
void func_003EC460(void);
int func_003EC8F0(void);
int func_003ECC20(void);
void func_003ECC90(void);
void func_003ECD00(void);
int func_003ECFC0(void);
int func_003ED310(void);
void func_003ED380(void);
void func_003ED3F0(void);
int func_003ED910(void);
int func_003EDBD0(void);
void func_003EDC70(void);
int func_003EDED0(void);
int func_003EE170(void);
void func_003EE1E0(void);
void func_003EE250(void);
int func_003EE3A0(void);
int func_003EE420(int, int);
#endif

#ifndef SW2E_FILE_EMP_ITEM_LIST_C
int func_003EE4A0(void);
void func_003EE4E0(void);
void func_003EEAE0(void);
#endif

#ifndef SW2E_FILE_EMP_LISTS_C
unsigned char *func_00390760(int);
void func_00390780(void);
unsigned char *func_00391250(void);
int func_00391260(int);
int func_00391700(int, int);
short func_00391830(int, int);
void func_00391910(void);
void func_00391B10(int);
void func_00391C30(void);
int func_00391C60(int);
unsigned char *func_00391C80(void);
unsigned char *func_00391C90(void);
unsigned char *func_00391CA0(void);
unsigned char *func_00391CB0(void);
void func_00391E60(void);
void func_00391EB0(void);
void func_00391F00(void);
void func_00391F50(void);
void func_00392340(int);
void func_00392440(int, int);
void func_00392570(int);
void func_00392850(void);
void func_00392AF0(void);
void func_00392D80(void);
void func_00392EB0(void);
void func_00393560(void);
void func_00395330(void);
void func_00395420(void);
void func_00395460(void);
void func_00395510(void);
int func_003956B0(void);
void func_003957E0(void);
void func_00395940(void);
void func_00395E20(unsigned char *, int);
void func_00395EC0(int);
void func_00395FA0(unsigned int, int);
void func_00396080(unsigned int, int);
void func_003963D0(void);
void func_00396410(unsigned char *);
void func_00396420(unsigned int *);
void func_00396480(unsigned int *);
unsigned char *func_00397160(void);
void func_00397170(void);
void func_003971B0(void);
void func_00397230(void);
void func_00397260(void);
void func_00397330(void);
int func_003973E0(void);
void func_00397430(void);
void func_00397540(void);
void func_00397660(void);
void func_00397700(int, int);
void func_00397830(void);
void func_003978F0(void);
void func_00397900(void);
void func_00397A10(void);
void func_00397AC0(void);
int func_00397AE0(float);
void func_00397B10(int);
void func_00397E00(void);
int func_00397E50(void);
int func_00397F00(void);
void func_00397F40(void);
void func_003986E0(int, int, void *, int);
void func_00398AA0(int, int, int, int);
void func_00398BD0(int, int, int);
void func_00398C90(int, int, int, int);
void func_00398D60(int, int, int);
void func_00398ED0(void);
int func_0039A160(void);
int func_0039A3B0(void);
int func_0039A630(void);
#endif

#ifndef SW2E_FILE_EMP_MAIN_C
int func_002FC220(int);
unsigned char *func_002FC2B0(void);
int *func_002FC2C0(void);
void func_002FC2D0(void);
int func_002FC4A0(void);
int func_002FC500(void);
void func_002FC560(void);
void func_002FC630(void);
void func_002FC660(void);
void func_002FC6F0(void);
int func_002FC7D0(void);
int func_002FC800(void);
int func_002FC860(void);
void func_002FC9A0(void);
int func_002FCAC0(void);
int func_002FCAF0(void);
int func_002FCB50(void);
void func_002FCD20(unsigned int *);
unsigned int func_002FCD60(void);
void func_002FCD70(unsigned int *, int);
int func_002FCE40(int);
void func_002FCF20(void);
void func_002FCFC0(int);
int func_002FD050(int);
void func_002FD0E0(int);
void func_002FD170(void);
void func_002FD180(int, int);
int func_002FD1D0(int, int, int);
int func_002FD280(int, int);
int func_002FD310(int, int);
int func_002FD3C0(int);
void func_002FD490(void);
int func_002FD4C0(int, int *);
int func_002FD580(int);
void func_002FD5A0(int, int *, int *, int *, int *);
int func_002FD660(int, int *);
int func_002FD6E0(int, int);
int func_002FD730(int, int *);
int func_002FD7C0(int, int, int *);
int func_002FD8B0(int *, int);
int func_002FD9F0(int, int *, int);
int func_002FDBA0(int *, int);
int func_002FDCB0(int, int *, int);
int func_002FDD90(int, int *, int);
int func_002FDE80(int, int);
void func_002FDF40(int);
void func_002FDF80(int);
int func_002FE240(unsigned int *, int);
int func_002FE2F0(int);
int func_002FE4A0(int);
int func_002FE610(int);
void func_002FE6C0(int);
void func_002FE830(int);
void func_002FECA0(int);
void func_002FED40(int);
void func_002FEDA0(int);
void func_002FEE40(int);
void func_002FEF20(int);
void func_002FF000(int);
void func_002FF0E0(int);
int func_002FF130(unsigned int);
int func_002FF1B0(unsigned int);
int func_002FF230(int, unsigned int);
void func_002FF330(int *, int *, int);
int func_002FF440(int, int);
int func_002FF590(int);
int func_002FF640(int, int);
int func_002FF6C0(int, int);
void func_002FF710(int *, unsigned int, int, int, int);
int func_002FF990(int, int, unsigned int *, int);
int func_002FFA70(int);
int func_002FFB70(int, int);
int func_002FFD60(int);
int func_002FFE10(void);
int func_002FFE40(void);
void func_002FFF00(int *, unsigned int, int, int, int);
int func_003001C0(void);
void func_00300270(int, int *, int *, int *, int *);
int func_003003C0(int *, int *, int *, int *);
int func_00300560(int *, int *);
int func_00300580(int);
int func_003005C0(int);
int func_00300600(int, int, int);
int func_003006F0(int, int, int, unsigned int *, int);
int func_00300920(int, int, int);
int func_003009E0(int, int, int);
void func_00300A90(int *, unsigned int, int, int, int);
int func_00300D80(unsigned int *, int);
int func_00300EF0(int, int);
int func_00300F80(unsigned int, unsigned int);
int func_00300FE0(unsigned int, unsigned int);
int func_00301040(int, int, unsigned int *, int, unsigned int *);
void func_00301290(int *, unsigned int, int, int, int);
int func_003014E0(int);
int func_003015B0(int);
int func_00301630(int);
int func_00301990(int);
int func_00301B70(int);
int func_00301D90(int);
int func_003020C0(int);
int func_003022F0(int);
int func_00302300(int);
void func_00302360(int *, unsigned int, int, int, int);
int func_00302630(int);
int func_00302900(int);
int func_00302B10(int);
int func_00302C50(int);
int func_00302E30(int);
int func_00303070(int);
int func_003030C0(int);
int func_00303420(int);
void func_003036B0(int *, unsigned int, int, int, int);
int func_00303930(int, unsigned int *, int);
int func_00303AC0(int, unsigned int *, int);
int func_00303CF0(unsigned int *, int);
int func_00303D90(unsigned int *, int);
void func_00303E60(int *, unsigned int, int, int, int);
void func_00304110(int *, unsigned int, int, int, int);
void func_003042A0(int *, unsigned int, int, int, int);
void func_00304460(int *, unsigned int, int, int, int);
void func_00304630(int *, unsigned int, int, int, int);
void func_003047F0(int *, unsigned int, int, int, int);
int func_00304980(int, int);
int func_003049F0(int, int, int);
int func_00304A80(unsigned int);
int func_00304C40(int);
void func_00304C80(int *, unsigned int, int, unsigned int *, int);
void func_00304DE0(int *, unsigned int, int);
int func_00305040(unsigned int);
void func_003051B0(int, int *, int, int *);
void func_00305480(unsigned int, int);
void func_00305630(int, int, int *);
int func_00305970(unsigned int, unsigned int *, int);
int func_00305AC0(unsigned int *, int, unsigned int *, int);
void func_00305B60(int, int, int *, int, int, unsigned int *, int, int, int);
int func_00305ED0(int, int, int *, int, int *, int, int);
int func_00306140(int, int, int *, int, int *, int, int, unsigned int *, int);
int func_00306520(unsigned int *, int);
void func_003065A0(int);
void func_00306970(int);
int func_00306C70(int *, int);
void func_00306CE0(int *, int);
void func_00306DD0(void);
void func_00306E30(void);
int func_00306F80(void);
void func_00307040(void);
int func_00307090(void);
int func_00307120(void);
void func_003071D0(void);
void func_003071E0(unsigned int);
unsigned int func_00307230(void);
int func_00307240(int);
int func_00307330(int);
int func_00307430(void);
int func_003074D0(int);
int func_00307550(int, int);
int func_00307610(int);
int func_00307970(int, int);
int func_00307AD0(int, int, int);
int func_00307C50(int);
void func_00307E00(void);
void func_00307F00(void);
void func_00307F50(void);
void func_00308050(void);
void func_003081E0(void);
void func_003082D0(void);
void func_003083C0(void);
void func_00308420(void);
void func_00308470(void);
void func_003084A0(void);
int func_00308500(void);
void func_003085F0(void);
void func_00308600(unsigned int);
int func_003086C0(unsigned int, int);
int func_00308890(unsigned int, int);
int func_00308980(unsigned int, int);
int func_00308B40(unsigned int, int);
int func_00308B70(int);
int func_00308BF0(unsigned int, int);
int func_00308F50(unsigned int, int);
unsigned int func_00308F80(unsigned int *, int, int);
int func_00309130(unsigned int, int, int, int);
void func_00309540(int *, int *, int);
int func_00309730(int *, int, int *);
int func_00309780(int);
int func_003097D0(unsigned int);
int func_00309A10(unsigned int, int);
int func_00309AC0(unsigned int, int);
int func_00309B50(unsigned int, int);
int func_00309C30(unsigned int, int, int);
int func_00309F90(unsigned int);
int func_00309FB0(void);
int func_0030A030(int, int);
void func_0030A2C0(unsigned int *, int);
int func_0030A470(int, int);
void func_0030A850(int);
void func_0030A870(int, unsigned int, int, unsigned int *, int, int);
int func_0030AAD0(int);
#ifndef SW2E_OWN_PROTO_func_0030AB20
int func_0030AB20(unsigned char);
#endif
int func_0030AB50(int);
int func_0030AB90(void);
void func_0030ABC0(void);
char *func_0030ABF0(int);
char *func_0030AC20(int, int);
int func_0030AC50(int);
int func_0030AC90(int, int);
int func_0030ACE0(int);
int func_0030AD20(int, int);
#ifndef SW2E_OWN_PROTO_func_0030AD80
int func_0030AD80(int);
#endif
void func_0030ADC0(int, int);
int func_0030AE80(int);
void func_0030AEC0(void *, int);
void func_0030AF20(int, int);
int func_0030AF70(void *);
int func_0030AFF0(int);
void func_0030B030(int, int);
int func_0030B090(int);
void func_0030B0D0(int, int);
void func_0030B150(int, int);
void func_0030B1B0(int, int, int);
int func_0030B240(int, int);
void func_0030B2B0(int);
int func_0030B2F0(int);
void func_0030B330(void);
int func_0030B3B0(int *);
void func_0030B440(int);
void func_0030B540(int);
void func_0030B640(int);
int func_0030B8F0(int, int, int *);
void func_0030BBD0(int, int);
int func_0030BDB0(int);
int func_0030BEE0(int);
int func_0030C020(int);
int func_0030C1C0(int, int);
int func_0030C250(int);
int func_0030C280(int, int);
int func_0030C320(int, int);
int func_0030C3C0(int, int);
int func_0030C440(int, int);
int func_0030C4E0(int, int *);
int func_0030C590(int);
int func_0030C660(int);
int func_0030C6A0(int);
int func_0030C6E0(int *, int, int);
int func_0030C7A0(int, int);
int func_0030C7F0(int, int);
int func_0030C810(int, int, int);
int func_0030C890(int, int);
void func_0030C920(int *, int);
int func_0030C9C0(int);
int func_0030CA50(void);
int func_0030CB00(int);
int func_0030CB50(int);
char *func_0030CB80(int);
void func_0030CC00(void);
void func_0030CC20(int);
void func_0030CC80(void);
#endif

#ifndef SW2E_FILE_EMP_MAP_LISTS_C
void func_00295070(int, int, int, float *, int, int, int, int);
void func_002969B0(int, int, int, int, int, int, unsigned char *, int, int);
void func_00296F20(int, int, int, int, int, int, unsigned char *, int, int);
void func_00298670(int, unsigned char *, int, int, int);
void func_00299B90(int, int, int, int, int, int, unsigned char *, int, int, unsigned char, unsigned char, int, unsigned char);
void func_0029A540(int, int, int, int, unsigned char *);
void func_0029A8F0(int, int, int, int, unsigned int, int);
unsigned char *func_0029B100(int);
void func_0029BBC0(void *, unsigned char *, void *, unsigned char, int, unsigned char *);
#endif

#ifndef SW2E_FILE_EMP_MENUS_C
int func_00398630(void);
void func_00398650(int);
void func_00398A80(void);
int func_0039A080(void);
int func_0039A0C0(void);
int func_0039A110(void);
int func_0039A540(void);
int func_0039A570(void);
int func_0039A5B0(void);
int func_0039AF30(void);
void func_0039AF70(void);
void func_0039B6B0(void);
void func_0039B700(void);
void func_0039B820(void);
void func_0039B890(void);
int func_0039B980(void);
unsigned char *func_0039BA50(void);
void func_0039BA60(int *);
void func_0039BB00(void);
void func_0039BB40(void);
unsigned char *func_0039BC10(void);
void func_0039BC80(void);
void func_0039BCB0(void);
void func_0039BCE0(void);
int func_0039BEE0(void);
int func_0039BF50(void);
void func_0039C3E0(void);
void func_0039C630(void);
int func_0039C690(void);
void func_0039C740(void);
void func_0039C780(void);
void func_0039C820(void);
int func_0039C9E0(void);
void func_0039D060(void);
int func_0039D4A0(void);
void func_0039D590(void);
void func_0039D5C0(void);
void func_0039D5E0(void);
void func_0039D610(unsigned char *, int, int);
void func_0039D6B0(int);
void func_0039D740(void);
int func_0039D930(int);
void *func_0039D950(int);
char *func_0039D990(int);
void func_0039DB70(void);
void func_0039E380(void);
void func_0039E470(void);
int func_0039E500(void);
void func_003E74B0(void);
void func_003E75D0(int);
void func_003E7600(int);
int func_003E76C0(void);
void func_003E7770(void);
void func_003E79B0(void);
void func_003E79C0(void);
void func_003E7C00(void);
#endif

#ifndef SW2E_FILE_EMP_MISC_UI_C
void func_003D8000(void);
void func_003D8230(void);
void func_003D8DF0(void);
void func_003D8F40(void);
void func_003D8FC0(void);
void func_003D8FF0(void);
void func_003D9020(void);
void func_003D9050(void);
void func_003D93F0(void);
unsigned char *func_003D9450(void);
unsigned char *func_003D9470(void);
int func_003D9E90(void);
void func_003DA7F0(void);
void func_003DA850(void);
void func_003DA890(void);
void func_003DA8B0(int);
void func_003DB0B0(void);
void func_003DB1B0(void);
void func_003DB460(int, int);
void func_003DB480(int, int);
void func_003DC030(void);
void func_003DC080(void);
int func_003DC2D0(int);
unsigned int func_003DCB00(int);
unsigned int func_003DCB30(int, int);
unsigned int func_003DCB70(int);
unsigned int func_003DCBB0(int);
unsigned int func_003DCBE0(int);
unsigned int func_003DCC10(int);
unsigned int func_003DCC40(int);
unsigned int func_003DCC70(int);
unsigned int func_003DCCA0(int);
unsigned int func_003DCCD0(int);
unsigned int func_003DCD00(int);
unsigned int func_003DCD30(int);
void func_003DCD60(unsigned char *);
void func_003DCD90(void);
void func_003DCDC0(void);
unsigned short func_003DCDF0(unsigned char **, unsigned char *);
#ifndef SW2E_OWN_PROTO_func_003DCE30
unsigned short func_003DCE30(unsigned char **, unsigned char **);
#endif
#ifndef SW2E_OWN_PROTO_func_003DCE70
unsigned short func_003DCE70(unsigned char **, int);
#endif
unsigned short func_003DCEB0(unsigned char *, unsigned char *);
#ifndef SW2E_OWN_PROTO_func_003DCEE0
unsigned short func_003DCEE0(unsigned char *, unsigned char *);
#endif
int func_003DCF00(int, int);
unsigned int func_003DD4A0(int);
void func_003DD660(int, int);
int func_003DD680(int);
void func_003DD6E0(int, unsigned short *);
#ifndef SW2E_OWN_PROTO_func_003DD710
void func_003DD710(int, unsigned char *);
#endif
void func_003DD730(int, unsigned char *);
int func_003DD750(int);
char *func_003DD790(int);
char *func_003DD7B0(int);
char *func_003DD7D0(int);
char *func_003DD7F0(unsigned char *);
void func_003DD970(void);
void func_003DD9A0(void);
void func_003DE700(void);
void func_003DE710(void);
void func_003DE7F0(void);
void func_003DE810(void);
void func_003DE830(void);
void func_003DE850(void);
void func_003DE8A0(void);
void func_003DE8B0(void);
void func_003DEA70(void);
void func_003DEA90(void);
void func_003DEAB0(void);
void func_003DEAD0(void);
void func_003DEB20(void);
#endif

#ifndef SW2E_FILE_EMP_OFFICER_C
unsigned char *func_002F2720(unsigned int);
int func_002F2780(unsigned char *);
unsigned int func_002F27D0(unsigned int);
int func_002F2840(unsigned int);
#ifndef SW2E_OWN_PROTO_func_002F2870
int func_002F2870(void);
#endif
char *func_002F2880(void);
char *func_002F2890(unsigned int);
char *func_002F2970(unsigned int);
char *func_002F2A10(unsigned int);
char *func_002F2A30(unsigned int);
char *func_002F2BB0(unsigned int);
unsigned short func_002F2C50(unsigned int);
unsigned int func_002F2DA0(unsigned int);
unsigned int func_002F2E20(unsigned int);
unsigned int func_002F2EA0(unsigned int);
unsigned int func_002F2F40(unsigned int);
unsigned int func_002F2FE0(unsigned int);
unsigned int func_002F3070(unsigned int);
unsigned int func_002F3110(unsigned int, int);
unsigned int func_002F31F0(unsigned int);
unsigned int func_002F32F0(unsigned int, unsigned int);
unsigned int func_002F3380(unsigned int);
int func_002F33F0(unsigned int);
int func_002F3440(unsigned int, int);
unsigned int func_002F34E0(unsigned int);
void func_002F3550(unsigned int, int);
int func_002F35C0(unsigned char *, int);
void func_002F3660(unsigned int, int);
unsigned int func_002F3700(unsigned char *);
int func_002F3770(unsigned int);
void func_002F37E0(unsigned int, int);
void func_002F3860(unsigned int, int);
int func_002F38C0(unsigned char *);
int func_002F38F0(unsigned int);
int func_002F3960(unsigned int, int);
int func_002F39F0(unsigned int);
void func_002F3A60(unsigned int, int);
void func_002F3AF0(unsigned char *, int);
void func_002F3B30(unsigned int, int);
unsigned int func_002F3BA0(unsigned char *);
int func_002F3BB0(unsigned int);
#ifndef SW2E_OWN_PROTO_func_002F3C20
unsigned int func_002F3C20(unsigned char *);
#endif
void func_002F3C30(unsigned int);
#ifndef SW2E_OWN_PROTO_func_002F3CF0
void func_002F3CF0(unsigned int, int);
#endif
unsigned int func_002F3DB0(unsigned char *);
int func_002F3DC0(unsigned int);
int func_002F3E30(unsigned int);
int func_002F3E70(unsigned int);
int func_002F3EC0(unsigned int);
int func_002F3EF0(unsigned int);
#ifndef SW2E_OWN_PROTO_func_002F3F20
int func_002F3F20(unsigned int);
#endif
void func_002F3F70(unsigned int, int);
unsigned int func_002F4010(unsigned char *);
int func_002F4080(unsigned int);
void func_002F40F0(unsigned int, int);
unsigned int func_002F41D0(unsigned char *);
int func_002F41E0(unsigned int);
int func_002F4250(unsigned int, int);
int func_002F42E0(unsigned char *);
int func_002F42F0(unsigned int);
void func_002F4360(unsigned int, int);
int func_002F43C0(unsigned int, int);
int func_002F4450(unsigned int);
void func_002F44C0(unsigned int);
int func_002F4510(unsigned int, int);
int func_002F45A0(unsigned int);
void func_002F4610(unsigned int);
int func_002F4660(unsigned int);
void func_002F46D0(unsigned int, int);
void func_002F4760(unsigned int, int);
#ifndef SW2E_OWN_PROTO_func_002F47A0
int func_002F47A0(unsigned int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002F4820
void func_002F4820(unsigned int, int, unsigned char);
#endif
int func_002F4900(unsigned int, int);
void func_002F4980(unsigned int, int, int);
int func_002F4A70(unsigned int);
void func_002F4AE0(unsigned int, int);
void func_002F4B70(unsigned int, int);
int func_002F4BB0(unsigned int, int);
int func_002F4C40(unsigned int);
void func_002F4CB0(unsigned int, int);
int func_002F4D40(unsigned int, int);
int func_002F4DD0(unsigned int);
void func_002F4E40(unsigned int, int);
int func_002F4ED0(unsigned int, int);
int func_002F4F60(unsigned int);
void func_002F4FD0(unsigned int, int);
int func_002F5060(unsigned int, int);
int func_002F50F0(unsigned int);
void func_002F5160(unsigned int, int);
int func_002F51F0(unsigned int, int);
int func_002F5280(unsigned int);
void func_002F52F0(unsigned int, int);
int func_002F5380(unsigned int, int);
int func_002F5410(unsigned int);
void func_002F5480(unsigned int, int);
int func_002F5510(unsigned int, int);
int func_002F55A0(unsigned int);
void func_002F5610(unsigned int, int);
void func_002F56A0(unsigned int, int);
int func_002F5730(unsigned int);
int func_002F57A0(unsigned int);
#ifndef SW2E_OWN_PROTO_func_002F57F0
int func_002F57F0(unsigned char);
#endif
#ifndef SW2E_OWN_PROTO_func_002F5840
unsigned char func_002F5840(int);
#endif
int func_002F5890(unsigned int);
void func_002F5930(unsigned int, int);
int func_002F59A0(unsigned int);
void func_002F5A10(unsigned int, int);
int func_002F5AA0(unsigned int);
void func_002F5B30(unsigned char *, int);
void func_002F5BE0(unsigned int, int);
int func_002F5C50(unsigned char *);
int func_002F5CC0(unsigned int);
int func_002F5D30(unsigned int);
void func_002F5DA0(unsigned int, int);
int func_002F5E10(unsigned int);
int func_002F5E80(unsigned int);
void func_002F5EF0(unsigned int, int);
int func_002F5F60(unsigned int);
int func_002F5FD0(unsigned int);
void func_002F6040(unsigned int, int);
int func_002F60B0(unsigned int);
int func_002F6120(unsigned int);
void func_002F6190(unsigned int, int);
int func_002F6200(unsigned int);
int func_002F6270(unsigned int);
void func_002F62E0(unsigned int, int);
int func_002F6350(unsigned int);
int func_002F63C0(unsigned int);
void func_002F6430(unsigned int, int);
int func_002F64A0(unsigned int);
int func_002F6510(unsigned int);
void func_002F6580(unsigned int, int);
int func_002F65F0(unsigned int);
int func_002F6660(unsigned int);
void func_002F66D0(unsigned int, int);
int func_002F6740(unsigned int);
int func_002F67B0(unsigned int);
int func_002F6850(unsigned int);
int func_002F68E0(unsigned int);
int func_002F6980(unsigned int);
void func_002F69F0(unsigned int, int);
int func_002F6A60(unsigned int);
void func_002F6AD0(unsigned int, int);
int func_002F6B40(unsigned int);
#ifndef SW2E_OWN_PROTO_func_002F6BB0
void func_002F6BB0(unsigned int, unsigned short);
#endif
int func_002F6FE0(unsigned int, int);
int func_002F7040(unsigned int, int);
void func_002F70A0(unsigned int, int, int);
int func_002F7160(unsigned int);
void func_002F7200(unsigned int);
void func_002F7270(unsigned int);
void func_002F7290(unsigned int);
int func_002F72E0(unsigned int);
void func_002F7300(unsigned int, int, int, int);
void func_002F7410(unsigned int);
int func_002F7550(unsigned int);
int func_002F75C0(unsigned int);
void func_002F7610(unsigned int);
int func_002F76B0(unsigned int, unsigned int);
int func_002F77A0(unsigned int, unsigned int);
int func_002F77F0(unsigned int, unsigned int);
int func_002F78C0(unsigned int, unsigned int);
int func_002F7900(unsigned int, unsigned int);
int func_002F7AD0(unsigned int, unsigned int, unsigned int, unsigned int);
unsigned int *func_002F7B10(void);
void func_002F7B20(int, unsigned int *, int);
void func_002F7C40(unsigned int *, int);
int func_002F7CE0(unsigned int, unsigned int);
int func_002F7EC0(unsigned int, int);
int func_002F7F80(unsigned int, int);
int func_002F8020(unsigned int, int);
int func_002F8070(unsigned int, int);
int func_002F80C0(unsigned int, int);
int func_002F8110(unsigned int, int);
int func_002F8160(unsigned int, int);
int func_002F8200(unsigned int, int, unsigned int);
int func_002F8250(unsigned int, int);
int func_002F82A0(unsigned int, int);
int func_002F82F0(unsigned int, int);
int func_002F8340(unsigned int, int);
int func_002F8390(unsigned int, int);
int func_002F8430(unsigned int, int);
int func_002F8480(unsigned int);
int func_002F8500(unsigned int, int);
int func_002F8570(unsigned int);
int func_002F85E0(unsigned int);
int func_002F8630(unsigned int, int);
int func_002F86B0(unsigned int, int);
int func_002F8710(unsigned int);
int func_002F8740(unsigned int, int);
int func_002F87A0(unsigned int);
int func_002F8900(unsigned int, unsigned int);
void func_002F90D0(unsigned int, int);
void func_0030AE40(unsigned int, int);
#endif

#ifndef SW2E_FILE_EMP_RAND_EVENTS_C
int func_003300D0(void);
int func_00330160(void);
int func_003301A0(int);
void func_003302F0(int);
int func_00330320(int, int);
int func_003303B0(int);
int func_00330440(int);
int func_00330650(int);
int func_00331010(void);
int func_003310A0(void);
void func_00331210(void);
int func_00331250(int);
int func_00331AE0(void);
void func_00331CB0(void);
int func_00331E70(void);
int func_00332610(void);
int func_00332EC0(void);
int func_00333190(void);
int func_00333650(void);
int func_00333A40(void);
int func_00334000(void);
void func_00334670(int);
int func_003346A0(void);
int func_003346F0(void);
int func_00334720(void);
int func_00334A50(void);
void func_00334A90(char *, int, int, int);
#endif

#ifndef SW2E_FILE_EMP_RELATIONS_C
void func_003E0290(void);
void func_003E0320(int);
void func_003E0450(void);
void func_003E0500(int, int, int, int, int);
void func_003E0730(void);
void func_003E0910(void);
void func_003E0AE0(void);
void func_003E0C90(int, int);
void func_003E0D40(void);
void func_003E0E70(int, int, int, int, int, int);
void func_003E0F30(void);
#endif

#ifndef SW2E_FILE_EMP_SCREENS_C
void func_0039F330(void);
void func_0039F580(void);
void func_0039F920(int, int);
void func_0039F940(int);
void func_0039F950(int);
void func_0039F9E0(int);
void func_003AF920(void);
void func_003AFAE0(void);
int func_003AFB00(unsigned int, unsigned int);
void func_003AFB50(unsigned int, unsigned int, int);
int func_003AFBD0(int);
int func_003AFC50(int);
int func_003AFCD0(int);
int func_003AFD40(unsigned int);
int func_003AFD70(int);
int func_003B0310(unsigned char *);
unsigned int func_003B0430(unsigned char *);
int func_003B0470(unsigned int, int);
int func_003B0B90(void);
char *func_003B0BD0(int);
char *func_003B0C10(int);
void func_003B0DA0(void);
void func_003B0DF0(void);
void func_003B1470(void);
unsigned char *func_003B2000(void);
void func_003B20F0(void);
void func_003B2140(void);
void func_003B2170(void);
void func_003B2200(void);
void func_003B2250(void);
int func_003B22C0(float);
unsigned char *func_003B2340(void);
void func_003B2360(unsigned short *, int);
void func_003B2390(unsigned short *, int);
int func_003B23C0(unsigned int);
void func_003B3470(void);
void func_003B38F0(void);
void func_003B3940(void);
void func_003B3970(int, int, int, int);
void func_003B4720(int, int, int, int);
void func_003B4A40(unsigned char *, int, int, int, int, int, int, int, int, int, int, unsigned char, int, int, int);
void func_003B4DE0(int, int, int, unsigned char, int, int, int);
void func_003B4E50(int, int, int, int, int, int, int);
void func_003B4EC0(int, int, int, int, int, int, int);
void func_003B51E0(int, int, int, int);
void func_003B5240(int, int, int, int);
void func_003B52A0(int, int, int, int);
void func_003B5410(int, int, int, int, int, int);
void func_003B55A0(int, int, int, int);
void func_003B55E0(int, int, int, int);
void func_003B5620(int, int, int, int);
void func_003B5660(int, int, int, int, int, int, int);
void func_003B56E0(int, int, int, int, int, int);
void func_003B5750(int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_003B57B0
void func_003B57B0(int, int, int, int, int, int);
#endif
void func_003B58A0(int, int, int, int, int);
void func_003B58E0(int, int, int, int, int, int);
void func_003B5930(int, int, int, int);
void func_003B5CA0(int, int, int, int, int, int);
void func_003B5CC0(int, int, int, int, int, int);
void func_003B5DF0(int, int, int, int, int, int);
unsigned char *func_003B5E90(void);
void func_003B6CD0(void);
int func_003B81B0(int);
int func_003B82C0(void);
int func_003B8440(void);
unsigned char func_003B8530(void);
int func_003B85C0(void);
int func_003B86B0(void);
unsigned int func_003B8850(void);
int func_003B8900(int, int);
int func_003B89C0(int);
int func_003B8A70(void);
int func_003B8CD0(int);
void func_003B8E00(void);
void func_003B9630(void);
void func_003B9760(void);
char *func_003B9770(int);
void func_003B9D80(void);
void func_003B9E00(void);
void func_003B9ED0(void);
void func_003B9FD0(void);
void func_003BA160(void);
void func_003BA1A0(void);
int func_003BA310(void);
void func_003BA4A0(int, int);
void func_003BA700(int, int);
int func_003BA790(int);
int func_003BA7F0(int);
void func_003BA8C0(int);
void func_003BA8F0(int, int, int, int, int);
int func_003BAB40(int);
void func_003BAB70(int);
void func_003BACA0(void);
void func_003BAD20(void);
void func_003BAE90(void);
char *func_003BAF40(unsigned int, int);
void func_003BB520(int);
void func_003BB5F0(void);
int func_003BB660(unsigned int, unsigned int);
int func_003BB6F0(char *, unsigned char **, unsigned char **);
void func_003BB7B0(int, int, int, int);
int func_003BB8E0(unsigned char, int);
unsigned char func_003BBEC0(unsigned int);
unsigned char func_003BBF30(unsigned int);
void func_003BBFA0(void);
void func_003BBFD0(void);
void func_003BC450(void);
void func_003BC5E0(void);
void func_003BC660(void);
void func_003BC760(void);
int func_003BC890(void);
unsigned char *func_003BCA80(void);
void func_003BCDD0(void);
void func_003BD160(void);
unsigned char *func_003BD210(void);
unsigned char *func_003BD290(void);
void func_003BD2A0(unsigned char *);
void func_003BD3F0(unsigned char *);
void func_003BD430(void);
void func_003BD4A0(void);
void func_003BD540(void);
void func_003BD580(void);
void func_003BD5C0(void);
void func_003BD600(void);
void func_003BD640(int, int, int, int);
unsigned char *func_003BD6F0(void);
void func_003BD710(void);
unsigned char *func_003BD870(void);
int func_003BD890(int);
int func_003BD900(void);
void func_003BE6B0(void);
void func_003BE940(unsigned char *);
void func_003BEC80(unsigned char *, float *);
void func_003BECE0(void);
void func_003BEF00(unsigned char *);
void func_003BF080(unsigned char *);
int func_003BF320(unsigned char *);
void func_003BF520(unsigned char *);
void func_003BF7E0(void);
void func_003BF820(void);
int func_003BF8F0(int, int);
void func_003BF990(int, int);
void func_003BF9C0(void);
void func_003BF9E0(unsigned char *);
int func_003BFBC0(unsigned char *, int);
#endif

#ifndef SW2E_FILE_EMP_STATE_BITS_C
void func_003280F0(int, int);
unsigned int func_00328190(int);
unsigned int func_00328DE0(int);
unsigned int func_00328FA0(int);
void func_00329030(void);
void func_00329090(int, int, int);
int func_00329160(int, int *, int *);
int func_00329220(void);
void func_003292D0(int, int);
void func_003294E0(int);
int func_00329540(int);
#endif

#ifndef SW2E_FILE_EMP_STORY_COND2_C
int func_003D00D0(void);
int func_003D02C0(void);
int func_003D02D0(void);
int func_003D0610(void);
int func_003D0950(int, int, int, int);
int func_003D0AB0(void);
int func_003D1020(void);
int func_003D1590(void);
int func_003D2060(void);
int func_003D24D0(void);
int func_003D2970(void);
int func_003D2C80(void);
int func_003D2F80(int);
int func_003D2FE0(void);
int func_003D31F0(void);
void func_003D3280(void);
void func_003D32C0(int);
void *func_003D36C0(void);
void func_003D36D0(void);
void func_003D3720(void);
void func_003D3770(void);
void func_003D37B0(int, int, int, int, int, unsigned char, int, int);
void func_003D38A0(int, int, int, int, int, int, int, int);
unsigned char *func_003D3960(void);
void func_003D3980(void);
void func_003D39F0(void);
void func_003D3A40(void);
void func_003D3A80(int, int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_EMP_TEXTS_C
void func_00370020(void);
void func_00370140(void);
void func_003701B0(void);
void func_003703A0(void);
int func_003704C0(int *);
int func_003707A0(int *, int);
int func_003708B0(int, int *, int);
int func_00370970(int *, int, int);
void func_00371030(void);
void func_003710C0(void);
void func_00371230(unsigned int, int);
void func_003712C0(int, int, int, int);
void func_003717A0(void);
int func_00372200(void);
int func_00372230(void);
char *func_00372250(int);
char *func_00372270(int);
char *func_00372290(int);
char *func_003722D0(int);
char *func_00372310(int);
char *func_00372350(int);
char *func_00372390(int);
char *func_003723D0(int);
char *func_00372410(int);
char *func_00372450(void);
char *func_00372460(void);
char *func_00372470(void);
char *func_00372480(int);
char *func_003724C0(void);
char *func_003724D0(int);
char *func_003724F0(int);
char *func_00372530(void);
char *func_00372540(unsigned int);
char *func_00372580(int);
char *func_003725A0(int);
char *func_003725F0(int);
char *func_00372630(int);
char *func_00372650(void);
char *func_00372660(int);
char *func_00372680(int);
char *func_003726B0(int);
char *func_003726E0(int);
char *func_00372710(int);
char *func_00372740(int);
int func_00372750(int);
char *func_00372780(int);
char *func_003727B0(int);
char *func_003727D0(int);
char *func_003727F0(int);
char *func_00372890(void);
char *func_003728A0(int);
int func_003728D0(unsigned int, int);
char *func_00372990(int);
char *func_003729C0(int);
char *func_003729F0(void);
char *func_00372A00(void);
char *func_00372A10(int);
char *func_00372A30(int, int);
char *func_00372B30(void);
char *func_00372B40(int);
char *func_00372B80(int);
char *func_00372BC0(int);
char *func_00372C00(int);
char *func_00372C40(int);
char *func_00372CF0(int);
char *func_00372D30(int);
char *func_00372D70(int);
char *func_00372DB0(int);
char *func_00372DD0(int);
char *func_00372DF0(int);
char *func_00372E10(int);
char *func_00372E30(int);
char *func_00372E50(void);
char *func_00372FF0(int);
char *func_00373010(int);
char *func_00373030(int);
int func_00373640(void);
int func_003736B0(void);
int func_00373720(void);
void func_00373790(int);
int func_003737A0(void);
void func_00373970(int, int, int);
void func_00373F60(void);
unsigned int func_00374E00(void);
int func_00374E10(void);
int func_00375B90(void);
int func_00375BF0(void);
int func_00375C10(void);
void func_00375CF0(void);
void func_00375D30(int);
void func_00375D60(void);
void func_00375E00(void);
void func_00375F90(void);
int func_003760C0(void);
int func_003760E0(void);
void func_003762C0(void);
void func_00376450(void);
void func_00376490(int, int);
#endif

#ifndef SW2E_FILE_EMP_TURN_C
void func_00320060(void);
int func_003200B0(int);
int func_00320260(void);
void func_003202B0(void);
void func_003203A0(void);
int func_003206F0(void);
void func_003209D0(void);
void func_00320A60(void);
void func_00320B00(void);
int func_00320E40(void);
void func_00320EE0(int *);
unsigned char *func_00320F00(void);
int func_00320F10(void);
int func_003210E0(void);
int func_00321180(void);
int func_00321200(void);
int func_00321290(void);
int func_003212C0(void);
int func_003214B0(void);
int func_003214C0(void);
int func_00321B10(void);
int func_00322030(void);
int func_003220B0(void);
int func_003220D0(void);
int func_003221D0(void);
int func_00322230(void);
int func_00322280(void);
int func_00322380(void);
int func_00322390(void);
int func_003223A0(int *);
int func_003225E0(int *, int *, int *);
int func_00322720(int);
void func_00322780(int *);
void func_00322850(int *);
void func_00322B00(int, int *);
void func_00322C70(int, int, unsigned int *);
void func_00322E80(int, int, unsigned int *);
void func_00323040(int);
int func_00323150(void);
void func_00323270(void);
void func_00323410(void);
int func_003234A0(void);
int func_00323570(void);
int func_003235A0(void);
void func_00323680(void);
int func_003236A0(void);
void func_003236F0(int);
int func_00323730(int);
int func_003237C0(void);
void func_00323840(int);
int func_00323BD0(int);
int func_00323C60(int);
unsigned char *func_00323F00(void);
int func_00324060(int, int *, int);
void func_003240D0(unsigned int *, int);
int func_003246C0(int, unsigned int *);
int func_003247E0(int, int *, int);
int func_003248A0(int *, int);
int func_00324910(int, int, unsigned int *, int, int *, int *, int *, int *, int *, int *);
void func_00325110(int *, int *);
void func_00325360(int);
void func_003253B0(void);
int func_00325500(void);
void func_003255C0(void);
int func_003256B0(int, int);
void func_00325710(void);
void func_00325B10(void);
int func_00325B40(int);
void func_00325BF0(void);
void func_00325C60(int);
void func_00325C90(void);
void func_00325D40(void);
void func_00325D60(void);
void func_00325D90(void);
void func_00325E80(int);
void func_00325F10(void);
void func_00325F90(void);
void func_00325FC0(void);
int func_00326000(int, int *, int *, int *, int *);
int func_003261C0(void);
void func_00326370(void);
void func_00326390(void);
int *func_00326490(void);
void func_003264B0(void);
void func_00326660(void);
void func_003266A0(void);
void func_003266D0(void);
void func_00326850(void);
void func_00326A20(void);
void func_00326A90(void);
void func_00326BD0(void);
void func_00326D30(void);
int func_00326E30(void);
void func_00327090(void);
void func_003270B0(void);
int func_003270F0(unsigned char *);
int func_00327140(int, int);
int func_00327170(int);
void func_003273D0(void);
void func_00327690(unsigned int);
unsigned int func_003276A0(void);
void func_003276B0(unsigned int);
unsigned int func_003276C0(void);
void func_003276D0(void);
void func_00329A00(void);
void func_00329A80(void);
void func_00329B60(void);
void func_00329BE0(void);
void func_00329C20(void);
int func_00329C70(void);
#endif

#ifndef SW2E_FILE_EMPIRE_CHALLENGE_C
int func_003F84B0(void);
void func_003F8740(unsigned char *);
int func_003F8840(void);
void func_003F88A0(void);
void func_003F88D0(void);
void func_003F89E0(void);
void func_003F8A50(void);
int func_003F8AB0(void);
#endif

#ifndef SW2E_FILE_EVENT_CMDS_C
float func_001D6C70(unsigned char *);
void func_001D7180(unsigned int *);
void func_001D73A0(unsigned char *);
void func_001D8170(unsigned char *);
void func_001D8490(unsigned char *);
void func_001D8940(unsigned char *);
void func_001D89C0(unsigned char *);
void func_001D8C50(unsigned char *);
void func_001D8DD0(unsigned char *);
void func_001D8F90(void);
void func_001D91F0(unsigned int *, int);
int func_001D93B0(unsigned int *, float *);
void func_001D9490(unsigned int *, int);
void func_001D96E0(void);
void func_001D9850(unsigned char *);
void func_001D9A40(unsigned char *);
void func_001D9AB0(unsigned char *);
int func_001D9BC0(int);
void func_001DA200(unsigned char *);
void func_001DA340(unsigned char *);
void func_001DA480(unsigned char *);
void func_001DA7C0(unsigned int *);
void func_001DA7D0(unsigned int *);
void func_001DAD50(unsigned int *, unsigned char *);
void func_001DADC0(unsigned char *);
void func_001DAEB0(unsigned char *);
void func_001DB0A0(unsigned char *, unsigned int *);
void func_001DB1A0(unsigned char *);
void func_001DB1E0(unsigned char *);
void func_001DB2C0(unsigned char *);
void func_001DB2D0(unsigned int *);
void func_001DB520(unsigned char *);
void func_001DB6B0(unsigned int *);
void func_001DB8E0(void);
void func_001DBB50(void);
void func_001DBBC0(unsigned short, int);
void func_001DC2B0(unsigned int *);
void func_001DC330(void);
void func_001DC3C0(void);
void func_001DC650(unsigned int *);
void func_001DC9A0(void);
unsigned int func_001DCDE0(unsigned int);
void func_001DD830(unsigned int *);
void func_001DE470(unsigned int *);
void func_001DE6D0(unsigned int *);
void func_001DE7B0(unsigned int *);
void func_001DE980(unsigned char *);
void func_001DECA0(unsigned char *);
void func_001DF330(unsigned char *);
void func_001DFD30(unsigned int *);
void func_001E1380(unsigned short);
void func_002723B0(unsigned char *, int, int);
void func_00272460(unsigned int *);
void func_00272610(unsigned int *);
#endif

#ifndef SW2E_FILE_EVENT_MISC_C
unsigned char *func_001C7FC0(int, int, int, unsigned int);
void func_001C95C0(int, int);
int func_001D0FF0(unsigned char *, unsigned char *, unsigned char *, float *);
int func_001D1170(unsigned char *, unsigned char *, unsigned char *, float *);
void func_001D1610(unsigned char *, int);
void func_001D7D90(unsigned char *);
void func_001D8590(unsigned char *);
void func_001DBD50(unsigned char *, unsigned char *);
void func_001DC040(unsigned char *);
void func_001EB2E0(unsigned char *, float *);
void func_001EC530(unsigned char *);
int func_001ED580(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_001EE9C0
void func_001EE9C0(unsigned char *, unsigned char);
#endif
#endif

#ifndef SW2E_FILE_EVENT_RUN_C
void func_001D6CE0(unsigned int *);
void func_001D7470(float, unsigned int *);
void func_001D76F0(unsigned char *);
void func_001D7760(void);
unsigned char *func_001D78D0(unsigned short);
void func_001D7920(void);
void func_001D79D0(float, unsigned char *);
void func_001D7AE0(int, unsigned char *, unsigned char, unsigned char, int);
void func_001D7BD0(void);
void func_001D8140(void);
void func_001D83D0(unsigned char *);
void func_001D8DB0(void);
void func_001D8E30(void);
void func_001D8E50(unsigned char *);
void func_001D8E90(unsigned char *);
void func_001D8EC0(float, unsigned char *);
void func_001D8EF0(int, int);
void func_001D8F10(unsigned char *);
void func_001D8F40(unsigned char *);
void func_001D91A0(unsigned char *, int);
void func_001D9280(unsigned char *);
void func_001D92E0(unsigned char *);
void func_001D9350(unsigned char *);
unsigned char *func_001D9610(int, int);
unsigned char *func_001D9670(int);
void func_001D9750(int);
void func_001D97B0(void);
void func_001D9810(unsigned char *);
void func_001DA7E0(unsigned char *);
void func_001DA850(unsigned char *);
void func_001DA8A0(unsigned char *);
void func_001DA8F0(unsigned char *);
void func_001DA940(unsigned char *);
void func_001DA980(unsigned char *);
void func_001DB1B0(unsigned char *);
void func_001DB660(unsigned char *);
void func_001DB8A0(unsigned char *);
void func_001DB8C0(void);
unsigned char *func_001DB8D0(void);
void func_001DB9F0(void);
void func_001DBC00(void);
unsigned char *func_001DBC60(void);
unsigned char *func_001DBCA0(unsigned short);
void func_001DBCF0(void);
void func_001DC430(void);
unsigned int func_001DCC10(unsigned int);
unsigned int func_001DCEB0(int);
void func_001DD350(unsigned short, unsigned short, unsigned short);
void func_001DD540(unsigned char *, float *, unsigned char);
int func_001DF110(unsigned int, int);
void func_001DFE70(unsigned short);
void func_001E01D0(float, unsigned short);
void func_001E08C0(void);
void func_001E0B40(int, int);
void func_001E0E60(int, unsigned char);
void func_001E10D0(int, const float *, const float *, const float *, const unsigned char *);
void func_001E1530(int);
int func_001E1900(void);
void func_001E1A20(unsigned int *, int);
void func_001E2100(void);
void func_001E2150(unsigned char *);
void func_001E2360(float);
void func_001E29C0(unsigned int *, int);
#endif

#ifndef SW2E_FILE_EVENT_TEST_MENU_C
int func_003B0340(unsigned char *);
int func_003B0370(unsigned char *, int);
void func_003B0A40(void);
void func_003B0AC0(int);
void func_003B0C70(int, int);
void func_003B0E40(void);
void func_003B10C0(void);
void func_003B1320(void);
void func_003B1490(unsigned char *, int);
void func_003B14E0(void);
void func_003B1A90(void);
void func_003B2010(void);
void func_003B20B0(void);
void func_003B21A0(void);
void func_003B24F0(void);
void func_003B27E0(void);
void func_003B39A0(int, int, int, int, int, int);
void func_003B3D50(int, int, int, int, int, int);
void func_003B3DD0(int, int);
void func_003B4FE0(int, int, int, int, int);
void func_003B5070(int, int, int, int, int);
void func_003B5300(int, int, int, int, int);
void func_003B53C0(int, int, int, int, int, int);
void func_003B5480(int, int, int, int, int, int);
void func_003B5820(int, int, int, int, int, int);
void func_003B5970(int, int, int, int, int, int, int);
void func_003B5AA0(int, int, int, int, int, int, int);
void func_003B5B30(int, int, int, int, int, int, int);
void func_003B5D50(int, int, int, int, int, int, int);
void func_003B5E10(int, int, int, int, int, int);
void func_003B5EA0(void);
int func_003B5F70(void);
void func_003B6080(void);
int func_003B6210(void);
void func_003B6260(void);
void func_003B6620(void);
void func_003B6760(void);
void func_003B67F0(void);
void func_003B6920(void);
void func_003B6D10(void);
void func_003B6E80(void);
void func_003B6F20(void);
void func_003B7090(void);
void func_003B7160(void);
void func_003B7210(void);
int func_003B7350(void);
int func_003B7A30(int);
unsigned char func_003B7AD0(void);
int func_003B7CF0(void);
int func_003B7EB0(void);
#endif

#ifndef SW2E_FILE_FIELD_C
void func_0018C490(unsigned char *, int);
void func_0018C500(void);
void func_0018C730(void);
unsigned int func_0018C7B0(unsigned int **, unsigned int *, int);
void func_0018C870(unsigned char *, unsigned int *);
void func_0018CA50(unsigned char *, unsigned int *);
void func_0018CA70(unsigned char *, unsigned int *);
void func_0018CA90(unsigned char *, unsigned int *);
void func_0018CAB0(unsigned char *, unsigned int *, unsigned int);
void func_0018CDA0(unsigned char *);
unsigned char *func_0018CE00(unsigned char *);
unsigned int func_0018D010(unsigned int *);
int func_0018D0A0(unsigned int *, unsigned int *);
void func_0018D100(unsigned char *);
void func_0018D140(unsigned char *);
void func_0018D460(unsigned char *);
void func_0018D9B0(unsigned char *);
void func_0018DA60(unsigned char *, unsigned char *, int);
void func_0018E210(unsigned char *, int);
void func_0018E6C0(int);
void func_0018E870(void);
void func_0018EA60(void);
int func_0018EC60(unsigned char *);
int func_0018ECA0(unsigned char *);
int func_0018ED40(unsigned char *);
void func_0018EF10(unsigned char *, int);
void func_0018EFC0(unsigned char *);
void func_0018F080(void);
void func_0018F1C0(void);
int func_0018F1E0(unsigned char *, void *, unsigned short *, unsigned int *);
unsigned short func_0018F500(unsigned char *, void *);
unsigned int func_0018F650(unsigned char *, void *);
void func_0018F680(unsigned short *, unsigned short *, unsigned short *, unsigned int);
#ifndef SW2E_OWN_PROTO_func_0018F6F0
unsigned int func_0018F6F0(unsigned short *, unsigned short *, unsigned int);
#endif
int func_0018F730(unsigned char *, unsigned char *, int, int);
int func_0018F7D0(unsigned char *, int, int);
int func_0018F800(unsigned char *, int);
int func_0018F890(unsigned char *, int, unsigned char);
void func_0018F9A0(unsigned char *, unsigned int);
int func_0018FC00(unsigned char *, int, unsigned char);
void func_0018FF30(unsigned char *, int, float *, float *);
#ifndef SW2E_OWN_PROTO_func_00190060
void func_00190060(unsigned char);
#endif
int func_001902A0(void);
void func_001902B0(void);
void func_001902D0(int);
int func_00190480(unsigned char *);
int func_00190590(unsigned char *, unsigned int);
int func_00190610(void *, unsigned int);
void func_001906B0(unsigned char *, unsigned char *, unsigned int, int);
#ifndef SW2E_OWN_PROTO_func_001907E0
unsigned char func_001907E0(unsigned char *, unsigned int);
#endif
void func_00190860(unsigned char *, unsigned char *, unsigned int, int, int);
int func_00190990(unsigned char *);
int func_00190B10(void *);
int func_00190B90(unsigned int *, void *);
void func_00190C00(unsigned int *, unsigned int);
unsigned int func_00190C30(void);
int func_00190C40(unsigned char *, unsigned int);
int func_00190CD0(unsigned char *, unsigned int);
unsigned int func_00190D50(void);
unsigned int func_00190D60(unsigned char *);
void func_00190DE0(char *, unsigned char *);
void func_00190E50(unsigned char *, float *, float *);
void func_00190FD0(unsigned char *, float *, float *);
void func_00191110(unsigned char *, float *, float *);
void func_001911A0(float *, float *);
void func_001911D0(float *, float *);
void func_00191200(float *, void *);
void func_00191240(unsigned int);
unsigned char *func_00191260(int, unsigned char, unsigned char, unsigned char, unsigned char);
unsigned char *func_001912B0(int);
int func_001912E0(unsigned char *, int, int);
unsigned char func_00191570(int, int, unsigned char *);
unsigned char func_00191830(int, int, unsigned char *);
unsigned char func_00191DE0(int, int, unsigned char *);
unsigned char func_001924E0(int, int, unsigned char *);
unsigned char func_001929D0(int, int, unsigned char *);
int func_00193450(unsigned int, unsigned char *);
void func_00214FC0(unsigned char *);
void func_0022BC70(unsigned char *, unsigned int);
void func_0022BF40(unsigned char *, unsigned int, unsigned char *, unsigned char *);
int func_0022CC10(unsigned char *, unsigned char *, unsigned char *, int);
int func_0022CC70(unsigned char *, unsigned char *, unsigned char *, int);
unsigned int func_002D6B50(void);
#endif

#ifndef SW2E_FILE_FIELD_PARTICLES_C
unsigned char *func_001D7740(int);
void func_00215F70(int, unsigned char *);
void func_00216DF0(void);
void func_002171E0(void);
void func_00217F40(int);
void func_00218710(float, float, float, float);
void func_00245570(unsigned char *);
int func_002456F0(unsigned char *, int, unsigned int *, int);
void func_002457D0(int);
void func_00245960(int, int);
void func_00246680(void);
void func_00247250(void);
void func_00247410(void);
void func_002474A0(void);
void func_002477B0(void);
void func_00247850(float, int);
void func_002478E0(float, int);
void func_00247AF0(void);
float func_002E5C60(float *);
int func_002E6A50(void);
void func_002E6A60(int);
void func_002E84B0(float *, unsigned char *);
#ifndef SW2E_OWN_PROTO_func_002E8830
void func_002E8830(void);
#endif
void func_002E88F0(void);
void func_002E8980(float);
void func_002E8ED0(int);
void func_002E8F70(void);
void func_002E8FC0(void);
void func_002E90F0(const float *, const float *, const float *);
void func_002E91C0(const unsigned int *);
void func_002E9220(unsigned int, unsigned int);
void func_002E94F0(int);
#endif

#ifndef SW2E_FILE_FILE_C
void func_00102410(void);
void func_00102610(void);
unsigned int func_00102680(int, int);
void *func_001026D0(int, int, void *, int, unsigned int, unsigned int, const char *, int);
unsigned int func_00102860(const char *);
void *func_00102880(const char *, void *, int, unsigned int, unsigned int, const char *, int);
int func_00102960(int);
void func_00102990(void);
void func_001029B0(void);
void func_00102A00(void);
#endif

#ifndef SW2E_FILE_FLD_EVENT_CMD_C
void func_00355FE0(void);
void func_00356050(void);
void *func_00356060(unsigned int);
unsigned char *func_00356090(unsigned char *);
unsigned char *func_003560D0(unsigned char *);
void func_00356110(void *);
void func_003561D0(void *);
void func_00356290(void *);
void func_00356310(void *);
void func_00356390(unsigned short);
void func_003563C0(unsigned short);
void func_003563F0(unsigned short);
void func_00356410(void *);
void func_00356450(unsigned int, unsigned short, unsigned int *, char *);
unsigned int func_003565C0(unsigned int);
void func_00356620(char *, int);
void func_00356690(int, char *, char *);
void func_00356750(void *);
void func_00356860(void *);
void func_003569A0(void *);
void func_00356B10(void *);
void func_00356C30(void *);
int func_00356D50(void *);
int func_00356E40(void);
int func_00356EF0(void);
void func_00356F00(void);
unsigned int func_00356F20(void);
void func_00356F70(void *);
void func_00356FD0(int);
void func_00357000(int);
void func_00357070(int);
void func_003570A0(int, int, int);
void func_003570D0(int, int, int, int, int);
void func_00357110(int);
void func_00357140(int, int);
void func_00357170(int, int);
void func_003571A0(int, int, int);
void func_003571D0(int, int);
void func_00357200(int, int);
void func_00357230(int, int, int);
void func_00357260(int, int, int);
void func_00357290(int, int, int);
void func_003572C0(int, int, int, int, int, int);
void func_00357310(int, int);
void func_00357340(int, int, int);
void func_00357370(int, int, int);
void func_003573A0(int, int, int, int, int);
void func_00357420(int, int, int, int, int);
void func_00357490(int, int, int, int, int);
void func_003574E0(int, int, int, int);
void func_00357570(int, int, int, int, int);
void func_003575C0(int, int, int, int);
void func_00357650(int, int, int, int);
void func_003576C0(char *, int, unsigned int, unsigned short, unsigned int, unsigned short);
void func_00357770(void);
void func_003577D0(void);
void *func_003577E0(unsigned int);
unsigned char *func_00357810(unsigned char *);
unsigned char *func_00357850(unsigned char *);
unsigned char **func_00357890(unsigned char **);
int func_003579E0(unsigned char **, unsigned char **);
int func_00357BA0(unsigned char **, unsigned char **);
void func_00357C20(void);
void func_00357C30(int);
void func_00357C90(int);
void func_00357D30(int);
void func_00357DD0(int);
void func_00357E70(void *);
void func_00357F00(int, unsigned char **);
void func_00358020(int, unsigned char **);
void func_003581E0(void *);
void func_003582B0(unsigned char **, unsigned char **);
void func_00358390(unsigned char **);
void func_00358460(void *);
void func_003586D0(void *);
unsigned char **func_00358880(int);
void func_00358910(void *);
void func_00358B60(void *);
void func_00358C40(void *);
void func_00358DB0(void *);
void func_00358E10(void *);
unsigned char **func_00358E50(int);
void func_00358F10(void *);
void func_00358FD0(void *);
void func_00359170(void *);
void func_003591F0(void *);
void func_00359350(void *);
void func_003595C0(void);
void func_00359670(void *);
void func_003596E0(void *);
void func_00359930(void *);
void func_003599E0(void *);
void func_00359A90(void *);
void func_00359B30(void *);
void func_00359D10(int, unsigned int);
void func_00359D70(int, unsigned int);
void func_00359DD0(int, unsigned int);
void func_00359E30(int, unsigned int);
void func_00359E90(int, unsigned int);
void func_00359EF0(int, unsigned int);
void func_00359F50(int, unsigned int);
void func_00359FB0(int, unsigned int);
void func_0035A010(int, unsigned int);
void func_0035A060(int, unsigned int);
void func_0035A0C0(void *);
void func_0035A290(int);
void func_0035A2C0(int);
void func_0035A2D0(int);
void func_0035A2E0(int);
void func_0035A2F0(int);
void func_0035A300(int);
void func_0035A310(int);
void func_0035A320(int);
void func_0035A350(int);
void func_0035A380(int);
void func_0035A3B0(void *);
void func_0035A4B0(void *);
void func_0035A620(void *);
void func_0035A760(void *);
void func_0035A850(void *);
void func_0035A910(void *);
void func_0035AB10(void *);
void func_0035AC60(void *);
void func_0035ADB0(void);
void func_0035AE60(void);
void func_0035AEA0(void);
void func_0035AEE0(void);
void func_0035AF70(void);
void func_0035B060(void);
void func_0035B190(void);
void func_0035B1D0(void);
void func_0035B210(unsigned char **, unsigned char **);
void func_0035B310(unsigned char **, unsigned char **);
void func_0035B420(unsigned char **, unsigned char **);
void func_0035B590(unsigned char **, unsigned char **);
void func_0035B5F0(unsigned char **, unsigned char **);
void func_0035B650(unsigned char **, unsigned char **);
void func_0035B6B0(unsigned char **, unsigned char **);
void func_0035B750(unsigned char **, unsigned char **);
void func_0035B7B0(unsigned char **, unsigned char **);
void func_0035B810(unsigned char **, unsigned char **);
void func_0035B870(unsigned char **, unsigned char **);
void func_0035B920(unsigned char **, unsigned char **);
void func_0035B9D0(unsigned char **, unsigned char **);
void func_0035BA30(void *);
void func_0035BB00(void);
void func_0035BB40(void);
void func_0035BB70(void);
void func_0035BBB0(void);
void func_0035BBD0(void *);
void func_0035BD70(void *);
void func_0035BF00(void *);
void func_0035BF80(void);
void func_0035C000(void *);
void func_0035C090(void);
void func_0035C0B0(void *);
void func_0035C160(void *);
int func_0035C1C0(void *);
unsigned int func_0035C510(void);
void func_0035C560(void *, int);
int func_0035C730(void *, int);
void func_0035C760(int);
int func_0035C790(void *, int);
void func_0035C800(int);
int func_0035C830(void *);
void func_0035C8C0(int);
void func_0035C8F0(void);
void func_0035C9D0(int, int);
#ifndef SW2E_OWN_PROTO_func_0035CA60
void func_0035CA60(unsigned short, unsigned short);
#endif
void func_0035CA90(unsigned short, unsigned short);
void func_0035CAC0(unsigned short, unsigned short);
void func_0035CAF0(int, int, int, int);
void func_0035CB30(unsigned short);
void func_0035CB60(unsigned short, unsigned short);
#ifndef SW2E_OWN_PROTO_func_0035CB90
void func_0035CB90(unsigned short);
#endif
#ifndef SW2E_OWN_PROTO_func_0035CBC0
void func_0035CBC0(unsigned short);
#endif
#ifndef SW2E_OWN_PROTO_func_0035CBF0
void func_0035CBF0(unsigned short);
#endif
#ifndef SW2E_OWN_PROTO_func_0035CC20
void func_0035CC20(unsigned short);
#endif
#ifndef SW2E_OWN_PROTO_func_0035CC50
void func_0035CC50(unsigned short);
#endif
void func_0035CC80(void);
#ifndef SW2E_OWN_PROTO_func_0035CCB0
void func_0035CCB0(unsigned short);
#endif
void func_0035CCE0(int, int);
void func_0035CD20(unsigned short);
void func_0035CD50(unsigned short);
void func_0035CD80(unsigned short);
void func_0035CDB0(unsigned short, unsigned short, unsigned short);
void func_0035CDF0(unsigned int, unsigned int, unsigned int);
void func_0035CE30(unsigned int, unsigned int);
void func_0035CE60(int, int);
void func_0035CEA0(int, int);
void func_0035CEE0(int, int, int);
void func_0035CF20(unsigned int);
#ifndef SW2E_OWN_PROTO_func_0035CF70
void func_0035CF70(unsigned short, unsigned short);
#endif
void func_0035CFD0(unsigned short);
void func_0035D020(unsigned short);
void func_0035D070(unsigned short);
void func_0035D0C0(void);
void func_0035D0F0(void);
void func_0035D120(void);
void func_0035D150(void);
void func_0035D190(void);
void func_0035D1D0(void);
void func_0035D210(void);
void func_0035D240(void);
void func_0035D270(void);
void func_0035D2A0(void);
void func_0035D2D0(unsigned int);
void func_0035D300(unsigned int, unsigned int);
#ifndef SW2E_OWN_PROTO_func_0035D330
void func_0035D330(unsigned short);
#endif
void func_0035D360(unsigned int, unsigned int, unsigned int);
void func_0035D3A0(void);
void func_0035D3E0(unsigned int);
void func_0035D410(unsigned int);
int func_0035D440(unsigned char *);
int func_0035D490(unsigned char *);
int func_0035D510(unsigned char *);
#endif

#ifndef SW2E_FILE_FONT_C
void func_00147580(int);
void func_00147680(void);
void func_00147770(void);
#endif

#ifndef SW2E_FILE_FX_PART_MOTION_C
void func_001BB7F0(int);
void func_001C1900(unsigned char *, unsigned char *, unsigned char *, unsigned int, unsigned int, int);
void func_001C2130(unsigned char *, unsigned char *, unsigned int);
int func_001C2270(unsigned char *, unsigned char *, unsigned int, float *);
void func_001C2540(float, unsigned char *, unsigned char *, float *, float *, unsigned int);
void func_001C28E0(unsigned char *, unsigned char *, unsigned int);
void func_001C2AF0(unsigned char *, unsigned char *, int);
int func_001C2D30(unsigned char *, unsigned char *, unsigned int, float *);
void func_001C3250(unsigned char *, unsigned char *, unsigned int);
#endif

#ifndef SW2E_FILE_FX_SHOW_AI_STEPS_C
void func_002AE5B0(unsigned char *);
void func_002AE680(unsigned char *);
void func_002AE750(unsigned char *, unsigned int, int);
void func_002AE8D0(float, unsigned char *, unsigned int, int);
void func_002AFC20(unsigned char *);
void func_002AFDD0(unsigned char *);
void func_002AFF50(unsigned char *, int);
int func_002B13F0(unsigned char *, unsigned char *);
float func_002B19A0(unsigned char *);
void func_002B1D00(unsigned char *, unsigned char *);
void func_002B20A0(unsigned char *);
int func_002B2510(unsigned char *);
void func_002B27F0(unsigned char *);
void func_002B29B0(unsigned char *);
int func_002B2E40(unsigned char *, unsigned char *);
#endif

#ifndef SW2E_FILE_GAP_CALLBACKS_C
int func_00191230(int, int, int, int *);
int func_001BB750(int, int, int, int *);
int func_001C9060(int, int, int, int *);
int func_00229F60(unsigned char *, unsigned char *);
int func_0022D680(unsigned char *, int);
int func_0022D6D0(unsigned char *, int);
int func_0022D770(unsigned char *, int);
unsigned int func_00246020(unsigned int, unsigned char *);
unsigned int func_00246120(unsigned int, unsigned char *);
unsigned int func_00246260(unsigned int, unsigned char *);
unsigned int func_00246380(unsigned int, unsigned char *);
unsigned int func_00246790(unsigned char *);
int func_00246860(float, unsigned char *);
unsigned int func_00246AD0(unsigned char *);
void func_00246AF0(unsigned char *);
int func_00246B10(float, unsigned char *);
#endif

#ifndef SW2E_FILE_GEN10_180000_C
float func_00183840(void);
void func_00184100(void);
int func_00184AE0(unsigned char *, int, int);
unsigned char func_001D9C80(unsigned char *, int, int, int);
#ifndef SW2E_OWN_PROTO_func_001DD0F0
void func_001DD0F0(int, int, int, int, int);
#endif
void func_001E1680(int, int);
void func_001E96F0(int);
void func_001E9D30(int);
void func_001EA860(unsigned char *, int, int);
void func_001EC380(unsigned char *);
float func_001ECC10(unsigned char *, int);
int func_001ED240(unsigned char *, int);
void func_001EF190(unsigned char *, int, int, int);
void func_001F78E0(void);
void func_001FA620(void);
void func_001FAF00(int);
void func_001FB6C0(void);
void func_00200290(unsigned int *, int);
void func_0020EAA0(int, int);
void func_00215790(void);
void func_00215850(int, unsigned int, unsigned int, int);
void func_00216B40(void);
int func_0022B890(unsigned char *, unsigned int *);
void func_0022EF90(unsigned char *, int, int);
void func_00236ED0(unsigned char *);
int func_00236F30(unsigned char *);
int func_00238930(unsigned char *, float *);
int func_00238F50(unsigned char *);
unsigned short func_00243C50(unsigned char *);
void func_00243DF0(unsigned char *, unsigned char *);
void func_00245D60(void);
int func_00245F20(int, unsigned char *);
void func_00247FA0(int, int, int);
void func_0024BF60(void);
void func_0025C160(unsigned char *, int);
void func_00269740(int);
void func_00269AF0(int);
int func_00273770(unsigned char *, int, float *);
void func_00273E40(void);
void func_00274C90(float, int, int);
float func_00275450(float, float, float);
void func_002754A0(void);
unsigned char func_00276B20(void);
void func_002784F0(void);
void func_00278500(void);
void func_002788F0(void);
void func_002789C0(void);
void func_00278CF0(void);
#ifndef SW2E_OWN_PROTO_func_00279140
void func_00279140(unsigned short, unsigned short, int, unsigned short, unsigned short, int);
#endif
void func_0027A040(void);
void func_0029CB20(int, int, unsigned char *);
int func_002A5C40(int);
void func_002A6470(void);
int func_002A6550(int, int, int);
void func_002A7840(void);
int func_002A7F20(int, unsigned char *);
void func_002ADA00(void);
void func_002ADDE0(void);
void func_002B4BE0(unsigned int, int, int, int, int, int, int, int, int);
void func_002C6BA0(unsigned char *, int, int, int, int, int, unsigned char *, int);
void func_002C7310(int, int, int, int, int, int, int);
void func_002CBA50(unsigned char *, float, float, float, float, int);
void func_002CBD80(float, float, float, float, unsigned char *);
void func_002CCDB0(int, unsigned char *);
void func_002CDD40(int, int, int, int, int, int, int);
void func_002CE0C0(int, int, int, int, int, int, int);
void func_002CE110(int, int, int, int, int, int, int);
void func_002D6930(int, int, int, int, int, int, int, int);
void func_002D6BF0(void);
int func_002D6FE0(int);
void func_002D75C0(unsigned char *);
void func_002D9310(unsigned char *);
void func_002D9400(unsigned char *);
void func_002D9EE0(unsigned char *);
void func_002DB9A0(void);
void func_0032C940(int, int, int, int, int);
void func_003701E0(int, int, int, int);
void func_00373050(void);
int func_003890D0(unsigned char *);
int func_00389770(unsigned char *);
int func_003898F0(unsigned char *);
int func_00393D30(void);
int func_00394100(void);
void func_003967D0(int);
void func_00399EE0(void);
void func_0039D770(void);
void func_0039D820(void);
void func_0039EB40(int);
void func_003A37D0(int, int);
void func_003A6060(int *, int *, int);
int func_003A62E0(int, int *, int *);
void func_003A8130(int *, int *, int *);
int func_003AAF80(int, int, int);
int func_003AEB80(void);
void func_003AF960(void);
int func_003BFDF0(void);
int func_003E4F40(void);
int func_003F0A00(unsigned char *);
void func_003F0EC0(int, int, unsigned char *);
#endif

#ifndef SW2E_FILE_GEN11_180000_C
int func_001820F0(int *);
void func_00183670(int);
void func_001C4B10(unsigned char *, unsigned char *, int, int);
void func_001C6830(void);
int func_001C7060(int, int, int, int, int, int);
int func_001CCD60(unsigned char *, int, unsigned char *, unsigned char *);
void func_001CEBC0(unsigned char *);
void func_001D0B20(unsigned char *);
int func_001D6BD0(unsigned int *, unsigned int *, int, int);
void func_001EA090(void);
int func_001ED010(unsigned char *, int *);
int func_001ED900(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_001F6070
int func_001F6070(unsigned char *);
#endif
int func_001F64F0(unsigned char *, int, int, int, int);
void func_001F66B0(unsigned char *, int, int);
void func_001F71C0(void);
void func_001FA710(void);
void func_001FE3E0(unsigned int *, int, int);
void func_001FE650(int);
void func_001FEA10(int, int);
void func_001FF6E0(int, unsigned int *);
void func_002045E0(unsigned char *);
int func_0020FA20(int);
void func_00218070(int);
int func_00218F30(void);
int func_00228460(void);
int func_0022B3C0(unsigned char *, unsigned long long *);
int func_0022DBE0(int);
void func_002371C0(int);
void func_00238E80(unsigned char *, int);
void func_0023B020(void);
void func_00246750(void);
void func_002467D0(unsigned char *);
void func_00248EB0(void);
void func_0024BAB0(void);
void func_0025A890(int, unsigned char *, int, int);
void func_0025B4C0(unsigned char *, int, int, int);
void func_002632B0(int);
void func_0028FBD0(int, int, int, int, int);
int func_00290C10(int);
int func_00290C90(int);
void func_00291650(unsigned char *, int);
void func_002918B0(int, int, int, int, int, int);
void func_00291AD0(int, int, int, int, int, int);
void func_00291CF0(int, int, int, int, int, int);
float func_00293750(int);
void func_00294760(unsigned char *, int *, int, unsigned char *, int);
void func_00298470(int, int, int, int);
void func_0029DD40(float, float, int, int, int, int);
int func_002A7E70(void);
void func_002B5C60(unsigned char *, int, int, int, int, int, int, int);
int func_002B6450(int, int);
int func_002B7DA0(int, int);
int func_002B7E30(int, int);
void func_002B9E40(float, int, int);
void func_002C6040(int, int, int, int, int, int);
void func_002C63A0(int, int, int, int, int, int);
void func_002C69D0(int, int, int, int, int, int, int);
void func_002C7A30(int, int, int, int, int, int, int);
void func_002C8500(int, int, int, int, int, int, int);
void func_002C8EF0(int, int, int, int, int, int, int);
void func_002C90E0(int, int, int, int, int, int, int);
void func_002C99F0(int, int, int, int, int, int, int);
void func_002CBEC0(int, int, int, int, int, int, int, int);
void func_002CC9B0(int *, int *, int);
void func_002D2790(int, int, int, int, int, int *, int, int);
#ifndef SW2E_OWN_PROTO_func_002D5FE0
void func_002D5FE0(float, int, int, int, int, int, int, int);
#endif
void func_002D6300(int, int, int, int, int, int, int, int);
void func_002D6B60(int, int, unsigned int *);
void func_002DBB70(void);
void func_002DC4D0(void);
void func_002DCD40(void);
void func_002DF6C0(void);
void func_002E6570(void);
int func_002EFBB0(void);
int func_002EFBC0(void);
unsigned short *func_0032A4F0(unsigned char *);
unsigned short *func_0032A7F0(unsigned char *);
unsigned short *func_0032A9A0(unsigned char *);
unsigned short *func_0032AB50(unsigned char *);
int func_0032F2E0(int);
int func_0032F7D0(int);
void func_00338150(void);
void func_003382B0(void);
void func_00369D30(int, int, int, int);
int func_0036FEF0(int, int);
int func_00372830(int, int);
void func_00372E60(unsigned int *, int);
void func_0037DF90(int, int, int, int);
int func_0037E1B0(int);
void func_003838B0(int, int);
void func_00387BC0(void);
void func_00388340(int, int, int, int, int, int, int, int);
void func_0039BA70(void);
void func_0039BAC0(void);
void func_0039BFC0(void);
void func_0039C1A0(void);
void func_0039C2C0(void);
void func_003A4DA0(int, int, int, int);
void func_003A5A80(void);
void func_003A8240(int);
void func_003B4740(int, int, int, int, int, int);
void func_003BCB30(int, int, int, int, int, int, int, int);
void func_003BDE90(int, int, int, int);
void func_003BFD80(void);
void func_003E3A50(int, int, int, int, int, int);
int func_003EE840(void);
int func_003F1020(int);
void func_003F11D0(void);
#endif

#ifndef SW2E_FILE_GEN12_180000_C
void func_001D1D10(unsigned char *);
void func_001DFA70(unsigned int *);
void func_001FE540(int);
void func_00299F60(int, int, int, int, int);
void func_002B4E80(unsigned char *, int *, unsigned short *, int, int, int, int);
void func_002D2A80(int, int, int, int, int, int);
int func_002ED150(void);
void func_002EE610(int, int);
void func_002EEB60(int, int);
void func_0037FB60(int, int, int, int, int);
void func_003876C0(int, unsigned int *, int, int, int, int, int, int);
void func_003AECD0(void);
void func_003AEDC0(void);
void func_003F0020(int, int, int, int, int);
#endif

#ifndef SW2E_FILE_GEN13_170000_C
void func_00178AC0(unsigned char *);
unsigned int *func_0017D590(unsigned int *);
unsigned int *func_0017D660(unsigned int *);
void func_0017D6C0(int);
int func_0017D7B0(void);
int func_0017D860(int);
int func_0017D8A0(int);
int func_0017D8E0(int);
int func_0017DCF0(int);
int func_0017DD60(void);
int func_0017DD80(void);
int func_0017DDA0(void);
void func_0017DDE0(void);
void func_0017DE50(void);
void func_0017DE70(int);
#ifndef SW2E_OWN_PROTO_func_0017DEA0
int func_0017DEA0(int);
#endif
void func_0017DF10(void);
void func_0017DF30(int, int);
void func_0017E010(int);
unsigned int func_0017E0A0(void);
#ifndef SW2E_OWN_PROTO_func_0017E0C0
void func_0017E0C0(unsigned char, int);
#endif
void func_0017E130(void);
void func_0017E140(unsigned int *);
#endif

#ifndef SW2E_FILE_GEN14_180000_C
void func_001D7040(unsigned char *);
void func_001D70F0(unsigned char *);
void func_001D7340(unsigned char *);
void func_001DDD80(unsigned char *);
void func_001DDE50(unsigned char *);
void func_001DE080(unsigned char *);
void func_001DE250(unsigned char *);
void func_001DE360(unsigned char *);
void func_001DE8B0(unsigned char *);
void func_001DEC30(unsigned char *);
void func_001DF9C0(unsigned char *);
void func_001DFC20(unsigned char *);
void func_0020E5C0(int, int, int);
int func_002434F0(unsigned char *);
void func_00263180(int);
int func_00271610(float, unsigned char *);
void func_00271870(void);
void func_00272A70(unsigned char *);
void func_002D7FF0(unsigned char *);
#endif

#ifndef SW2E_FILE_GEN15_180000_C
void func_002287F0(int);
int func_0022D7C0(unsigned char *, int);
void func_002696B0(int);
void func_00273D00(void);
void func_00273D50(void);
void func_00274400(void);
void func_0028FE20(int, int, int, int, int);
void func_0029B4D0(int, int, int, int);
void func_0029CA20(int, int, unsigned char *);
void func_002A5080(unsigned char *, unsigned char *, int);
void func_002AA0C0(int, int, int);
void func_002AAE10(int, int, int, int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_00380EB0
void func_00380EB0(float, int, int, int, int, int);
#endif
void func_003819E0(int, int, int, int);
void func_003BD940(int, int, int, int, int);
void func_003EF980(int, int, int, int, int, int, int);
void func_003EFB90(int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_GEN16_180000_C
void func_002445A0(unsigned char *, unsigned char *);
void func_002A5130(void);
void func_00380A40(int, int, int, int, int, int, int);
void func_003DA010(int, int);
#endif

#ifndef SW2E_FILE_GEN17_180000_C
void func_00386900(int, int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_GEN18_180000_C
void func_001EC790(void);
int func_0020A7E0(int *, float *, int);
void func_002911C0(void);
void func_002DF670(unsigned char *);
void func_003820C0(int, int, int, int, int);
void func_003853A0(void);
void func_0039F590(void);
void func_003E7C10(void);
#endif

#ifndef SW2E_FILE_GEN20_180000_C
void func_001D0970(unsigned char *);
void func_001DA490(unsigned int *);
void func_001F63A0(unsigned char *, int, int, int, unsigned char);
void func_00201F80(unsigned char *);
void func_00287360(int, int, int, int, int, int, int, int, int);
void func_002B5870(unsigned char *, int, int, int, int, int, int, int, int);
void func_002CC190(unsigned char *, unsigned long long, int, int, int, int, int, int, int, int);
void func_002CCE60(int, int, int, int, int, int, int, int, int);
void func_002CD080(int, int, int, int, int, int, int, int, int);
void func_002CD780(int, int, int, int, int, int, int, int, int);
void func_002D0540(int, int, int, int, int, int, int, int, unsigned char, int, int, int, int, int);
void func_00324340(int, int, unsigned int *, int, unsigned char *, int *, unsigned int *, unsigned char *, int *, unsigned char *, int *);
void func_0032F8A0(void);
void func_003315E0(int);
void func_00331720(int);
void func_00331860(int);
void func_003319A0(int);
void func_00391A10(void);
void func_0039C540(int);
void func_003AF220(void);
void func_003BC6B0(int, int);
#endif

#ifndef SW2E_FILE_GEN21_180000_C
float func_00180F00(float, unsigned char *);
void func_00187CE0(unsigned short *);
void func_001C2740(unsigned char *, unsigned char *);
void func_001C27C0(unsigned char *, unsigned char *);
void func_001C5C70(float, unsigned char *, unsigned char *, int);
void func_001C5D40(float, unsigned char *, int);
int func_001C72F0(int, int, int, int);
void func_001D6DE0(unsigned char *, unsigned int *);
#ifndef SW2E_OWN_PROTO_func_001FBFB0
int func_001FBFB0(float, int);
#endif
void func_00200360(float *);
void func_002095D0(int, unsigned char *);
void func_0020EFB0(float, float *, float *);
void func_0020F040(float *, unsigned char *, int, int);
void func_00210ED0(int, int);
void func_00211110(int, int);
void func_00228180(void);
int func_0022D6E0(unsigned char *, int);
int func_0022D710(unsigned char *, int);
void func_002372A0(int);
void func_00239F50(int);
void func_002409B0(unsigned char *);
void func_0025BE80(unsigned char *, int, int, int);
void func_0025C750(unsigned char *);
void func_002695F0(int);
void func_002697C0(int);
void func_002698A0(int);
void func_0026FC90(int);
void func_00274A20(float *, int);
void func_002856D0(int, int, int, int, int, int);
void func_00287280(void);
#ifndef SW2E_OWN_PROTO_func_002874C0
void func_002874C0(int, int, int *, int *);
#endif
void func_0028F860(unsigned char *);
void func_002A7A50(void);
void func_002B6000(unsigned char *, int, int, int, int, int, int, int, int, int);
void func_002B9040(int, int, int, int, int, int, int, int, int);
void func_002CDD90(int, int, int, int, int, int, int);
void func_002CDE50(float, float, int, int, int, int, int, int, int, int);
void func_002CE030(int, int, int, int, int, int, int);
void func_002D7F80(unsigned char *);
void func_002D8050(int);
void func_002D8060(int);
void func_002D81D0(unsigned char *);
void func_002D8950(unsigned char *);
void func_002D8F60(unsigned char *);
int func_002D9010(unsigned char *);
void func_002D94F0(unsigned char *);
void func_002D9590(unsigned char *);
void func_002D9640(unsigned char *);
void func_002DA2C0(void);
void func_002DA2D0(unsigned char *);
void func_002DA8C0(unsigned char *);
int func_002DAEE0(void);
void func_002DB700(void);
float func_002DBAF0(float, float);
int func_002E6510(float);
void func_002E65D0(void);
void func_002EF280(void);
void func_002EF7F0(void);
void func_002EF870(void);
void func_002EF8F0(void);
void func_002EF970(void);
void func_002EF9F0(void);
void func_00373A70(void);
void func_003823B0(void);
void func_00382D80(int, int, int, int, int, int, int);
void func_0038F740(void);
void func_00395AC0(void);
void func_0039BD40(void);
int func_003A3F20(void);
int func_003AC7E0(void);
float func_003AFE50(unsigned char *);
float func_003AFF70(unsigned char *);
void func_003B3A60(int, int, int, int, int, int, int);
void func_003BA520(int);
void func_003BE750(float *);
void func_003EFCB0(int, int);
#endif

#ifndef SW2E_FILE_GEN22_180000_C
void func_00182C30(void);
void func_00183FF0(void);
void func_00187DA0(unsigned short *);
void func_001C5230(unsigned char *);
void func_001DCF10(int, int, int);
void func_001EA230(int);
void func_001EC900(unsigned char *, int, int);
void func_002098E0(int);
float func_0020A2F0(int);
void func_0020FA70(void);
void func_002180F0(int);
void func_00218790(int, int);
void func_00218C40(int, int);
void func_00239520(int);
void func_00239C80(unsigned char *);
void func_0024AC00(int, int, float *, int, int);
void func_00262AD0(void);
void func_00263BD0(int, int);
void func_00270C90(int, int);
void func_0027A0C0(unsigned int *, unsigned int *, int);
void func_0027A1B0(unsigned int *, int);
void func_00294C30(unsigned char *, int *, unsigned char, unsigned char, int);
void func_0029B5A0(int, int, int, int, int);
void func_0029F790(unsigned char *, unsigned char *, unsigned char *, int);
void func_002A5790(void);
void func_002A5D00(void);
void func_002A5ED0(void);
void func_002C24B0(float, unsigned char *);
#ifndef SW2E_OWN_PROTO_func_002D6A40
int func_002D6A40(int);
#endif
#ifndef SW2E_OWN_PROTO_func_002D6AE0
int func_002D6AE0(int, int);
#endif
void func_003298B0(void);
int func_00343670(unsigned char **);
void func_00349DF0(unsigned char *, unsigned char *, int, int);
int func_00372C80(int, int);
void func_003914C0(void);
void func_0039F340(void);
void func_003AAD30(void);
void func_003DE3A0(int, int);
#endif

#ifndef SW2E_FILE_GEN23_180000_C
void func_001C39A0(int, int);
void func_001D7420(unsigned char *);
void func_001E3260(unsigned char *);
void func_001E32B0(unsigned char *);
void func_0020DDF0(int, int);
void func_00256580(unsigned char *);
void func_00259670(int);
void func_0027F610(void);
void func_00290770(int, int, int, int);
void func_0029CC10(int, int, unsigned char *);
int func_0032D9C0(void);
int func_0038C420(unsigned char *);
int func_0038E880(int);
int func_0038E8F0(int);
int func_0038ED70(void);
void func_003AFD90(void);
void func_003EA470(int, int, unsigned int *, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_GEN24_180000_C
void func_00180D10(unsigned char *);
int func_00184FA0(int);
void func_00185210(void);
int func_001BBEA0(int);
void func_001C4A00(unsigned char *, int);
void func_001C7730(void);
void func_001C7CE0(void);
void func_001E98E0(int);
int func_001EAC90(unsigned char *, unsigned char *);
void func_001EB8C0(unsigned char *);
void func_001EE970(int, int);
void func_001F6FF0(void);
void func_0020ECE0(void);
void func_0020ED30(void);
int func_00229E50(int, unsigned char *);
void func_0022A200(int *, unsigned char *);
int func_0022A5E0(int *, int);
void func_0022D910(int);
void func_0022D9C0(unsigned int *);
void func_0022F510(void);
void func_00247970(void);
void func_00271A10(int, int);
void func_00273B10(void);
void func_00278150(int);
void func_002787E0(void);
void func_00278FC0(int, unsigned short *, int, int, int);
void func_00279010(float, float, int, short *, int, int, int);
void func_00279070(float, float, int, int, short *, int, int, int);
unsigned long long func_002790E0(int, int);
#ifndef SW2E_OWN_PROTO_func_002863E0
void func_002863E0(unsigned long long, int, int, int, int, int, int);
#endif
void func_00290390(int, int, int, int);
void func_0029D230(int, int, int, int, int);
void func_002A7CE0(void);
void func_002A9610(int, int, int, int, int, int, int);
void func_002CE160(int, int, int, int, int, int, int);
void func_002D68F0(void);
#ifndef SW2E_OWN_PROTO_func_002D6990
void func_002D6990(float, float, int, int, int, int, int, int, int);
#endif
void func_002D8280(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_002D8730
void func_002D8730(unsigned char *, int, int);
#endif
void func_002E0000(int, int, int, int, int);
void func_002E0040(int, int, int, int, int);
void func_002E18C0(unsigned char *, float *, int);
void func_002E67B0(int, int);
void func_002EF080(int, int, int, int, int, int, int);
void func_00382770(int, int, int *);
void func_00383270(int, int, int, int);
void func_003832E0(int, int, int, int, int);
void func_00383330(int, int, int, int, int, int);
void func_00383610(int, int, int, int, int);
void func_00383650(int, int, int, int, int, int *, int *);
void func_00383AB0(int, int, int, int, int, int);
void func_00383C40(int, int, unsigned char *, int);
void func_0038F560(void);
void func_003A5E20(void);
void func_003A6450(int *, int *, int);
#endif

#ifndef SW2E_FILE_GEN25_180000_C
void func_00188740(unsigned char *);
void func_001D7670(int);
void func_001EC180(unsigned char *);
void func_001EE3B0(unsigned char *);
void func_001F5EB0(unsigned char *, int);
void func_00236FC0(int);
void func_00237410(unsigned char *);
void func_00237550(unsigned char *);
void func_0023A0C0(unsigned char *);
void func_002D7970(unsigned char *);
void func_002D7C60(unsigned char *, float *, float);
void func_002D7E30(unsigned char *);
void func_002E1820(unsigned char *);
void func_00388200(int, int);
void func_003AF040(void);
void func_003B3E70(int, int, int, int, int, int, int, int, int, int);
void func_003BD7A0(void);
#endif

#ifndef SW2E_FILE_GEN26_180000_C
void func_00399CD0(void);
#endif

#ifndef SW2E_FILE_GEN27_180000_C
void func_0018A290(short *, int, int);
void func_001D0C20(unsigned char *, int);
#ifndef SW2E_OWN_PROTO_func_001F9AC0
void func_001F9AC0(int, int, int, int);
#endif
void func_0025FF80(unsigned char *, int);
void func_00286CA0(int, int, int);
void func_0028A580(int, int, int, int, int, unsigned char);
void func_0028AD00(int, unsigned char, unsigned char, int);
void func_0028B1D0(int, unsigned char, unsigned char, int);
void func_0028B730(int, unsigned char, unsigned char, int);
void func_00295C70(int, int, int, int);
void func_002966E0(unsigned char *, int, int, int, int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_0029A1C0
void func_0029A1C0(int, int, int, int, unsigned char *, int, int, int, int, int, int);
#endif
void func_0029ABA0(int, int, int, int, unsigned char *, int, int, int *, int);
void func_0029AE90(int, int, int, int, unsigned char *, int, int, int *, int);
void func_002A86A0(int);
void func_002BF9E0(float, unsigned char *);
void func_002D1800(int, int, int, int, unsigned char);
void func_002D1C70(int, int, int, int, unsigned char);
void func_002D2160(int, int, int, int, unsigned char);
void func_002D8DA0(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_002E6800
void func_002E6800(int, int, int, int);
#endif
void func_0037F610(int, int, int, int, int *);
void func_0037FD50(int, int, int, int);
void func_0038ED90(void);
#endif

#ifndef SW2E_FILE_GEN29_180000_C
void func_00179320(void);
int func_0017E240(float, unsigned int *, int, int, int);
void func_0017E600(int *, unsigned char *, int, int, int);
void func_001C53F0(unsigned char *, unsigned char *, int);
int func_001ED310(int, int);
int func_002450D0(unsigned char *);
void func_00247530(unsigned char *, int, int, int);
void func_002D15C0(int, int, int, int, int, int);
void func_002D16E0(int, int, int, int, int, int);
void func_002D8480(unsigned char *);
void func_0038FDD0(void);
void func_00391FA0(void);
void func_0039C490(int);
void func_003A53D0(unsigned char *, unsigned char);
int func_003B8D70(int, int, int);
void func_003D96A0(int, int);
void func_003F0800(unsigned char *);
#endif

#ifndef SW2E_FILE_GEN2_180000_C
void func_00183240(void);
void func_001EB860(unsigned char *);
void func_001EEEE0(unsigned char *, int);
int func_001FF1B0(int);
int func_00207190(int, int);
void func_00207260(unsigned char *, unsigned char *);
void func_0020E8C0(int, int, int);
void func_0020FC40(void);
#ifndef SW2E_OWN_PROTO_func_0022A120
void func_0022A120(int *, int);
#endif
void func_0022B950(unsigned char *);
void func_0028F4C0(unsigned char *);
void func_002974A0(int, int, int, int, int, int, int);
int func_0029A170(unsigned char *, int);
void func_0029B900(int, int, int, int, int *);
void func_0029CAB0(int, int, unsigned char *);
#ifndef SW2E_OWN_PROTO_func_0029CEB0
void func_0029CEB0(int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_0029D310
void func_0029D310(int, int, unsigned char *, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002AA020
void func_002AA020(int, int, int, int, int, int, int, int);
#endif
void func_002AA150(int, int, int);
void func_002C7C00(unsigned char *, int, int, int, int, int, const unsigned char *, int);
void func_002C7FA0(int, int, int, int, int, int, int, int);
void func_002CA060(int, int, int, int, int, int, int);
void func_002CA490(int, int, int, int, int, int, int);
void func_002D6D70(void);
void func_002D8240(unsigned int *);
int func_002DAC30(void);
void func_002DB4F0(void);
void func_002DB800(void);
void func_002E0640(unsigned char *, int, int);
void func_002E14E0(int, int, int);
int func_00320F60(void);
int func_003217D0(void);
int func_00323F10(int, int, int *, unsigned char *);
void func_003273E0(void);
void func_0032CFF0(void);
void func_0032FF70(int);
int func_0036D9B0(int, int);
void func_00371850(void);
void func_00373540(void);
int func_00374040(int);
void func_0038AD60(unsigned char *);
int func_0038C6B0(int);
void func_003A97C0(int *, int, int);
int func_003CBBB0(void);
int func_003E12A0(void);
void func_003ECD90(void);
void func_003ECEB0(void);
void func_003ED7F0(void);
void func_003EE2E0(void);
int func_003EF290(int, int);
int func_003EF400(int, int);
int func_003F16C0(unsigned int *);
int func_003F17D0(void);
int func_003F1900(unsigned int *);
int func_003F2090(unsigned int *);
int func_003F2200(unsigned int *);
int func_003F2400(void);
int func_003F2440(unsigned int *);
int func_003F2610(unsigned int *);
int func_003F2740(void);
int func_003F2810(unsigned int *);
int func_003F2A00(void);
#endif

#ifndef SW2E_FILE_GEN30_180000_C
int func_0017DC00(int);
int func_0017DC50(int, int);
int func_00181020(unsigned char *);
void func_00203C70(unsigned char *);
int func_0022D600(unsigned char *, int);
void func_002AA1E0(unsigned char *, int, int, int, int, int, int *, int, int);
void func_002AB4E0(int, int, int, int, int, int *, int, int);
int func_002C2340(unsigned char *, int);
void func_002C8720(unsigned char *, int, int, int, int, int, int *, int);
void func_002C92A0(unsigned char *, int, int, int, int, int, int *, int, int);
void func_002D0F10(int, int, int, int, int, int);
void func_002E73B0(void);
void func_002E7AA0(int);
void func_0034E760(unsigned char *);
void func_0036C530(void);
void func_0038E020(void);
void func_003ABC80(void);
void func_003EDF50(void);
#endif

#ifndef SW2E_FILE_GEN31_180000_C
void func_0021A4A0(void);
void func_00290F90(int *);
void func_0029CC70(int);
int func_002B7320(int, unsigned char, int, int);
void func_002CAE90(unsigned char *, int *);
#endif

#ifndef SW2E_FILE_GEN32_180000_C
void func_0017EAE0(unsigned char *, int *, int, int);
void func_001823A0(unsigned char *);
int func_002054C0(int, unsigned char *, unsigned char *, int, int, int, int, int);
int func_00228580(int, int);
int func_0022D2E0(int, int);
unsigned short func_00240E70(unsigned char *, unsigned short, int, int);
void func_002641B0(int, int);
void func_002D37F0(float, int, int, int, int, int, int, int, int, int, int);
void func_002D7230(float, unsigned char *, unsigned char *);
void func_002EA600(unsigned char *, int, int, int);
void func_0033E470(void);
#endif

#ifndef SW2E_FILE_GEN33_180000_C
void func_001CF430(float, unsigned char *, int);
unsigned char *func_00208270(unsigned char *, unsigned char *);
unsigned char *func_0020EEC0(unsigned char *);
int func_00228320(unsigned int *);
int func_002283A0(unsigned int *);
int func_00228A00(unsigned int *, int);
int func_00228B40(unsigned int *);
int func_00229800(unsigned int *);
void func_00246B40(unsigned char *);
void func_00248D10(int, unsigned char *, int, int);
void func_00297890(unsigned char *, int, int, int);
void func_002E5810(void);
int func_002E59C0(unsigned int *);
int func_002E5A40(unsigned int *);
void func_0036C9A0(void);
void func_0037ED80(int, int, int, int, int *, int *, int);
void func_003B34A0(int);
#endif

#ifndef SW2E_FILE_GEN34_180000_C
#ifndef SW2E_OWN_PROTO_func_002B7EC0
int func_002B7EC0(unsigned char *, unsigned char *, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002B9360
int func_002B9360(unsigned char *, unsigned char *, int);
#endif
#endif

#ifndef SW2E_FILE_GEN35_180000_C
#ifndef SW2E_OWN_PROTO_func_002CC560
void func_002CC560(unsigned char *, unsigned long long, int, int, int, int, int, int, int, int, int, int, int, int, int);
#endif
void func_00320790(void);
#endif

#ifndef SW2E_FILE_GEN36_180000_C
int func_001829E0(int);
void func_002039F0(unsigned char *, int);
void func_002072C0(unsigned char *, int);
int func_0022C690(int, int, unsigned long long *);
void func_0022F120(unsigned char *, unsigned char *, unsigned char *, int, int);
void func_00237200(unsigned char *);
void func_00278A20(void);
#ifndef SW2E_OWN_PROTO_func_00289640
int func_00289640(int, int, int, int, int, int, int);
#endif
int func_0028C4A0(int);
void func_002944D0(void);
#ifndef SW2E_OWN_PROTO_func_002ABFD0
void func_002ABFD0(int, unsigned char *, int);
#endif
int func_002DCD80(int, unsigned int *);
#endif

#ifndef SW2E_FILE_GEN37_180000_C
void func_00290CE0(int, int, int, int, int);
void func_002937E0(int, unsigned int *);
#endif

#ifndef SW2E_FILE_GEN38_180000_C
int func_00237D00(unsigned char *);
int func_002ECA70(void);
#endif

#ifndef SW2E_FILE_GEN39_180000_C
int func_001EFD50(unsigned char *, unsigned char *);
void func_0024B330(int, int);
#ifndef SW2E_OWN_PROTO_func_002AC330
void func_002AC330(int, int, int, int *, unsigned char *, unsigned char, unsigned char);
#endif
void func_002DCF00(unsigned char *);
#endif

#ifndef SW2E_FILE_GEN3_180000_C
int func_001EDAD0(unsigned char *, unsigned short *, int);
void func_001F49A0(unsigned long long *, unsigned char *, int);
int func_0020FD50(int);
void func_00217BC0(void);
int func_00245FC0(unsigned char *, int);
void func_00254210(void);
void func_00254310(void);
void func_00263280(int);
int func_00290470(void);
int func_0029CFB0(unsigned char *, int);
void func_0029DE30(float, float, float, float *);
void func_002BFB90(unsigned short *, int);
int func_002C2EE0(int, int, int);
void func_002C80A0(int, int, int, int, int, int, int);
void func_002CD480(int, int, int, int, int, int, int);
void func_002D83E0(unsigned char *, int);
void func_002E0590(int, int, int);
void func_00328D00(int, int);
void func_00328EC0(int, int);
void func_0032FAA0(void);
void func_0032FDD0(int, unsigned char *, unsigned int *);
void func_00364980(void);
void func_00374EE0(int);
void func_00375030(int, int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_00375140
void func_00375140(int, int, int, int);
#endif
void func_003832B0(int, int, int);
int func_00389050(void);
void func_0038F5E0(void);
int func_0039ADA0(void);
int func_0039BDC0(void);
int func_003CE530(void);
int func_003CEB30(void);
int func_003CEDD0(void);
int func_003CEF30(void);
int func_003CF500(void);
int func_003D18D0(void);
void func_003E9460(float);
void func_003ED990(void);
int func_003F1D40(unsigned char *);
#endif

#ifndef SW2E_FILE_GEN40_180000_C
int func_00255310(int *);
void func_0029B1C0(int, int, int, int, int, int, int, int, int, int);
void func_002A9D10(unsigned char *, int, int, int, int, int, int, int, int);
void func_003A3420(int);
float func_003B00A0(unsigned char *);
#endif

#ifndef SW2E_FILE_GEN41_180000_C
void func_002CE8B0(int, int, int, int, int, int, int, unsigned char, int, int, int, int);
void func_0032D3C0(int);
#endif

#ifndef SW2E_FILE_GEN42_180000_C
void func_003DFD80(int, int, int, int, int, int, unsigned char *, unsigned char *);
#endif

#ifndef SW2E_FILE_GEN43_180000_C
void func_002CB5B0(int, int, int, int, int, int, int, int, int, int, int, unsigned int *, int);
void func_00392FF0(int);
void func_003DA1B0(void);
#endif

#ifndef SW2E_FILE_GEN44_180000_C
#ifndef SW2E_OWN_PROTO_func_00383360
void func_00383360(int, int, int, int, int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_003D4080
void func_003D4080(int, int, int, int, int, int, int);
#endif
#endif

#ifndef SW2E_FILE_GEN45_180000_C
void func_0024A9B0(void);
void func_002C2B40(int, int *);
#endif

#ifndef SW2E_FILE_GEN46_180000_C
void func_00202F60(unsigned char *);
void func_00212380(int, int *, unsigned char *);
void func_00238AE0(unsigned char *, int);
int func_00271CF0(unsigned char *, int);
void func_002B3940(unsigned char *);
void func_002D7AD0(unsigned char *);
int func_003A9B00(void);
void func_003AD790(void);
#endif

#ifndef SW2E_FILE_GEN47_180000_C
int func_0017DC30(void);
int func_0017DCE0(void);
void func_001D0FD0(int);
void func_001FFA60(float, unsigned char *);
void func_001FFA80(float, unsigned char *);
void func_001FFAA0(float, unsigned char *);
void func_0022B800(unsigned long long *, unsigned long long *);
void func_00237B50(int);
void func_00247060(int);
void func_002470B0(int);
int func_00254080(int);
void func_002540B0(void);
int func_002861B0(void);
void func_00290750(int);
int func_0029D210(unsigned char *);
int func_0029D220(unsigned char *);
void func_0029F3A0(int, int);
void func_002CD920(unsigned int *, int, int, int);
void func_002CFA00(int, int, int, int, int, int, int, int, int, int, int, int);
void func_002E06F0(int);
void func_002E52F0(void);
void func_002EB210(void);
int func_002EE5E0(void);
int func_0033D3E0(int *);
void func_00383240(int, int);
#endif

#ifndef SW2E_FILE_GEN48_180000_C
void func_0017E040(int);
void func_0017E080(int);
void func_0017E110(int);
void func_001817E0(void);
int func_001EDB50(unsigned char *);
void func_001FCC90(void);
int func_00215400(unsigned short *, int);
void func_00229E30(void);
void func_00244490(unsigned char *, unsigned char *);
void func_002444A0(unsigned char *, unsigned char *);
void func_00244540(unsigned char *);
int func_00246610(void);
void func_0025CD50(int);
void func_00267D10(int);
void func_002688F0(int);
void func_0027F6F0(void);
void func_0028C310(void);
void func_002966C0(int, int, int, int, int, int, int);
void func_002989E0(int, int, int, int);
void func_0029D1F0(int, unsigned char *, int);
void func_0029EDF0(unsigned char *);
void func_0029EE00(unsigned char *, int);
void func_002A69D0(int);
#ifndef SW2E_OWN_PROTO_func_002AA7B0
void func_002AA7B0(unsigned char *, int, int, int, int, int, int, int, int, int);
#endif
void func_002AFB80(unsigned char *);
void func_002C8AC0(int, int, int, int, int, int, int);
void func_002D8030(void);
int func_002DA090(void);
void func_002DBA90(void);
void func_002DBAA0(void);
void func_002DBAB0(void);
void func_002E6260(void);
void func_002E6790(void);
void func_002ED170(void);
void func_002EF390(int, int, int, int);
void func_002EFB40(void);
void func_00370A00(void);
void func_0038F480(void);
void func_003E4AD0(void);
#endif

#ifndef SW2E_FILE_GEN49_180000_C
void func_001EC5C0(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_002AA1C0
void func_002AA1C0(void);
#endif
void func_0036E740(int);
#endif

#ifndef SW2E_FILE_GEN4_180000_C
#ifndef SW2E_OWN_PROTO_func_001E95F0
void func_001E95F0(int *, int, int, int, int);
#endif
void func_001EE4A0(int);
void func_001F0960(float *, float *, float *);
void func_00216990(void);
void func_00255D00(unsigned char *);
void func_00255E00(int);
float func_0029FB30(unsigned char *);
void func_002A6040(void);
void func_002A62D0(void);
void func_002A6FF0(unsigned char *, int);
void func_002A73F0(unsigned char *, int);
void func_002A9EC0(int, int, int, int, int, int, int);
void func_002D8CA0(unsigned char *);
void func_002E63B0(unsigned char *);
void func_002EB0F0(void);
int func_00323CD0(int, int, int, int *);
int func_003251B0(int, int, int, int *, unsigned char *);
void func_00328470(void);
int func_0036BB80(int);
void func_003752D0(void);
void func_0038B830(unsigned char *);
int func_003955A0(float);
void func_003E2C60(int);
int func_003F2030(void);
#endif

#ifndef SW2E_FILE_GEN50_180000_C
#ifndef SW2E_OWN_PROTO_func_001EB970
void func_001EB970(unsigned char *);
#endif
int func_002153C0(unsigned short *);
void func_00261470(unsigned char *, unsigned char *);
int func_002C33C0(unsigned char *, int);
void func_002CD2C0(int, int, int, int, int, int, int, int, int);
void func_002D07E0(int, int, int, int, int, int, int, int, unsigned int *, int);
#endif

#ifndef SW2E_FILE_GEN51_180000_C
void func_001C66C0(unsigned char *);
int func_001D6B60(float);
void func_001EB630(unsigned char *);
void func_001EE570(int);
void func_00207930(unsigned char *);
void func_00239E60(unsigned char *);
void func_002580C0(unsigned char *);
void func_00262130(void);
void func_002AFA20(int);
#endif

#ifndef SW2E_FILE_GEN52_180000_C
void func_001EC3C0(unsigned char *);
void func_001EC450(unsigned char *);
int func_001EDE10(unsigned char *, int);
int func_001EDFB0(unsigned char *, int);
void func_00218E80(void);
int func_0022CD40(int, int, int);
void func_002481C0(unsigned char *, int, int);
unsigned char *func_002CC130(unsigned long long *, int, int, int);
void func_003BE110(void);
#endif

#ifndef SW2E_FILE_GEN53_180000_C
int func_002456C0(int, int, int);
void func_00287A10(int, int, int, int, int, int);
void func_00297C00(unsigned char *, int, int, int, int, int);
void func_0029D6F0(unsigned char *);
int func_002B89E0(int);
int func_002BFF70(unsigned char *);
void func_002CF370(int, unsigned char *, int, int, int, int, int, unsigned char *, int, int);
unsigned int func_0038DC80(int);
void func_003DACA0(void);
#endif

#ifndef SW2E_FILE_GEN54_180000_C
int func_0017E1A0(int *, int, float *);
void func_001887A0(unsigned short *);
void func_001EBFC0(unsigned char *, int);
#endif

#ifndef SW2E_FILE_GEN55_180000_C
void func_001D1B50(unsigned char *);
void func_001EC210(unsigned char *);
int func_001ED100(int, int, int);
int func_001EF6B0(unsigned char *, unsigned char *, int, int);
void func_00206080(unsigned char *);
int func_0020CC60(int, int, unsigned char *, unsigned char *);
void func_00229140(void);
void func_0022ECD0(int);
void func_002554B0(unsigned char *);
void func_00256310(unsigned char *);
void func_00258920(unsigned char *);
void func_00259400(unsigned char *);
int func_00271E70(unsigned char *);
void func_0027E220(int, int);
int func_0027FC60(unsigned char *);
int func_002863C0(int, int);
void func_002875F0(int, int, unsigned char *, unsigned char *);
void func_00288990(void);
void func_00288AA0(void);
void func_0028FB40(unsigned char *);
void func_00296340(int, int, int, int, int, int, int);
void func_00296930(int, unsigned char *, unsigned char *);
void func_00297530(int, int, int, int, int, int, int);
void func_0029A610(int, int, int, int, int, int);
int func_002BCFA0(unsigned char *, unsigned char *, int);
void func_002D5CE0(int, int, int, int, int, int, int, int, unsigned char, unsigned char);
int func_002DC510(unsigned char *, unsigned int *);
void func_002DC5C0(unsigned char *);
int func_002DF700(int, int);
int func_002DF770(float, unsigned char *);
void func_002E6070(int, int, int, int);
void func_002E74E0(void);
void func_0037DDD0(int, int, int, int);
void func_0038B5C0(void);
void func_0039D9D0(int, int, int, int, int, int, int, int, int, int, int, int, int, int);
void func_003B69A0(void);
void func_003D47A0(int, int, int, int);
void func_003D6F90(void);
void func_003EBE60(void);
void func_003ED480(void);
void func_003EDD00(void);
void func_003F0CE0(int, int, unsigned char *, int, int, int, int);
#endif

#ifndef SW2E_FILE_GEN5_180000_C
int func_001FDC50(unsigned char *);
int func_00203BA0(unsigned char *);
void func_00240B30(unsigned char *);
void func_0024B940(void);
void func_002EA9A0(void);
int func_003223E0(void);
void func_003239F0(unsigned char *, int);
void func_0039CA60(void);
#endif

#ifndef SW2E_FILE_GEN6_180000_C
void func_001DEFB0(int, int);
int func_001EA680(unsigned char *, unsigned int *);
void func_001FA790(void);
void func_0020BF50(int, int, unsigned char *);
void func_00240A60(unsigned char *, int);
int func_00240C00(unsigned char *);
unsigned short func_00242C40(unsigned char *, unsigned int *, int);
void func_00244430(unsigned char *);
void func_002CBE60(unsigned char *, int, int, int, int, int);
void func_002D6560(unsigned char *, int, int, int, int, int);
int func_002D8370(void);
void func_002DB680(void);
void func_002DB8A0(void);
void func_002DB900(void);
void func_002E5F80(int, int, int, int, int);
void func_003253F0(void);
void func_00328820(void);
unsigned short *func_0032AE60(unsigned short *);
void func_00396530(unsigned char *);
void func_00396680(unsigned char *);
void func_0039AC20(void);
int func_0039F040(void);
void func_003A48E0(void);
void func_003AE8E0(int);
int func_003AEAE0(void);
int func_003AF5B0(void);
void func_003EC130(int);
#endif

#ifndef SW2E_FILE_GEN7_180000_C
void func_002D32B0(int, int, int, int, int, int);
void func_00373B60(void);
int func_00374250(void);
void func_00395C90(void);
void func_0039DF30(void);
void func_0039E2F0(void);
void func_003BD230(void);
#endif

#ifndef SW2E_FILE_GEN8_180000_C
void func_00180BF0(void);
void func_00184410(void);
void func_00184550(void);
void func_001D1360(unsigned char *, unsigned char *);
void func_001D1A40(unsigned char *);
void func_001DF5E0(unsigned char *);
void func_001DF890(unsigned char *);
int func_001E1860(int);
void func_002015A0(unsigned char *);
void func_002032F0(unsigned char *);
void func_00212790(int, int, int);
void func_00212910(int);
void func_00237040(unsigned char *);
int func_00239140(unsigned char *, int);
#ifndef SW2E_OWN_PROTO_func_00242900
int func_00242900(unsigned char *, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002431F0
int func_002431F0(unsigned char *, int, int);
#endif
float func_002545C0(unsigned char *);
void func_00263630(int);
void func_0029F3C0(unsigned char *);
void func_0029F930(float, unsigned char *);
void func_002A8030(int);
void func_002AEE90(float, int, int);
int func_002BEC60(unsigned char *, int);
int func_002CDF40(int);
void func_00329DA0(int);
void func_0032FC80(void);
void func_0036BD10(void);
void func_0036C200(void);
void func_0036E8D0(int);
void func_00393680(void);
void func_0039E020(void);
void func_0039E170(void);
void func_0039E250(void);
int func_003A9C20(void);
void func_003AC220(void);
void func_003AF670(void);
int func_003DFAB0(unsigned char *, int);
void func_003EC970(void);
void func_003ED040(void);
void func_003F0630(int, int, int);
#endif

#ifndef SW2E_FILE_GEN9_180000_C
void func_001C6960(void);
void func_001C6AC0(void);
void func_001C6C80(void);
void func_001C6E40(void);
void func_001C6FA0(void);
void func_001F70A0(int, int, int);
void func_00239AD0(unsigned char *);
void func_002A9660(int, unsigned char *, int, int, int, int, int, int);
void func_002B55E0(unsigned char *, int, int, int, int, int, int, int);
void func_002B59D0(unsigned char *, int, int, int, int, int, int);
void func_002B5D70(unsigned char *, int, int, int, int, int, int);
void func_002C66A0(unsigned char *, int, int, int, int, int, int);
void func_002C7410(unsigned char *, int, int, int, int, int, int);
void func_002C81D0(unsigned char *, int, int, int, int, int, int);
void func_002C8BC0(unsigned char *, int, int, int, int, int, int);
void func_002C9D30(unsigned char *, int, int, int, int, int, int);
void func_002CA160(unsigned char *, int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_GEN_180000_C
int func_00181F20(int);
void func_00183130(void);
#ifndef SW2E_OWN_PROTO_func_00183410
int func_00183410(int, int, int, int, int);
#endif
void func_001849F0(void);
void func_00184DD0(void);
void func_00185390(void);
void func_001854C0(void);
void func_00187C90(unsigned short *);
unsigned char func_00192F50(int, int, int);
void func_001C3A60(int);
void func_001C4AC0(int);
void func_001C4F60(int, int);
void func_001C4FF0(int);
void func_001C5040(int, int);
void func_001C51A0(int, int);
void func_001C5F50(int *);
void func_001C7620(void);
void func_001C77D0(int);
void func_001C7B80(void);
void func_001CBBA0(void);
void func_001D0E60(int);
void func_001D0F20(int);
void func_001D14B0(int, int);
int func_001D1540(void);
void func_001D1980(int);
void func_001D6B90(void);
int func_001D6CB0(int);
#ifndef SW2E_OWN_PROTO_func_001D75D0
void func_001D75D0(void);
#endif
void func_001DA9A0(int, int);
#ifndef SW2E_OWN_PROTO_func_001DC490
int func_001DC490(int, int);
#endif
void func_001DC6E0(void);
void func_001DF170(void);
void func_001DF1C0(unsigned int *, int, int);
#ifndef SW2E_OWN_PROTO_func_001E1480
void func_001E1480(int, int, int, int);
#endif
int func_001E17E0(int);
int func_001E1930(int);
float func_001E1970(int);
void func_001E3010(int);
int func_001EBB40(int, int);
void func_001EBD10(int);
void func_001EC2A0(int);
void func_001EC620(int);
int func_001EE210(int);
int func_001EF850(int, int, int, int);
void func_001F6B60(int);
void func_001FB440(void);
void func_001FB660(void);
void func_001FB8E0(void);
int func_001FBE60(float, unsigned int);
void func_001FC800(void);
void func_001FCAA0(int, int);
void func_001FCAE0(void);
void func_001FCC50(void);
void func_001FE330(unsigned int *, int);
int func_001FF160(int);
#ifndef SW2E_OWN_PROTO_func_001FF200
int func_001FF200(int);
#endif
int func_001FF260(unsigned short *, int);
int func_001FF290(unsigned short *, int);
int func_001FF2C0(unsigned short *, int);
#endif

#ifndef SW2E_FILE_GEN_1E8000_C
void func_001E97D0(void);
void func_001E9850(int);
void func_001E9960(void);
void func_001E9980(void);
void func_001EA650(void);
void func_001EAC00(int, int);
void func_001EBA60(int, int);
void func_001EBC20(int);
void func_001EBC70(int);
void func_001EBEE0(int, int);
void func_001EC4E0(int);
int func_001ECB20(int, int);
void func_001ED160(int, int, int);
void func_001EE6B0(int, int);
void func_001EE750(int, int);
void func_001EEB70(int);
void func_001EEBF0(int);
void func_001EEC50(int);
void func_001EECE0(int, int);
void func_001EEDE0(int, int);
#endif

#ifndef SW2E_FILE_GEN_200000_C
void func_00203E40(int);
void func_00204000(int);
int func_0020A550(int, int, int);
int func_0020BAC0(int, int, int, int);
void func_0020C3B0(int, int, int);
void func_0020C7E0(int, int, int);
void func_0020CA20(int, int, int);
void func_0020CDC0(int, int, int);
void func_0020D490(unsigned char *, int);
void func_0020DA70(unsigned char *, int);
void func_0020DD40(unsigned char *, int);
int func_0020E0D0(int, int);
int func_0020E230(int);
int func_0020E310(int);
int func_0020E7B0(void);
int func_0020EDA0(int, int);
void func_0020EE50(void);
void func_0020FEF0(int);
void func_002128B0(int, int);
void func_002129B0(int);
void func_00213F90(void);
#ifndef SW2E_OWN_PROTO_func_00214E00
void func_00214E00(float);
#endif
void func_00214E50(int);
int func_00215480(int);
int func_00215550(int, int);
int func_00215660(int, int, int);
void func_00216D60(void);
void func_00217E80(int);
int func_002184D0(int, int);
int func_002185B0(int, int);
void func_00218670(int, int, int, int);
void func_002186E0(unsigned int *, unsigned int *, unsigned int *, unsigned int *);
void func_00218FB0(int);
int func_0021A3B0(int, int);
int func_0021A400(int, int, int);
void func_0021A440(void);
int func_0021A640(int);
void func_00228E70(void);
int func_00229050(int);
void func_002290E0(void);
int func_002292F0(int);
void func_00229FC0(int, int, int);
int func_0022B820(int, int *);
int func_0022CC20(int, char *, char *, int);
void func_0022D550(int);
int func_0022D740(unsigned char *, int);
int func_0022DBB0(void);
int func_0022DC40(void);
int func_0022DC70(void);
int func_0022DCA0(void);
int func_0022DCD0(void);
void func_0022DD80(int, int);
void func_0022DDC0(int, int);
void func_0022DE00(int, const char *);
void func_0022DE80(void);
void func_00236D90(int);
void func_00236DD0(int);
void func_002374B0(int, unsigned char *);
void func_002377C0(int);
void func_00237B10(int);
void func_00237DE0(int);
void func_00237E90(int);
void func_00237ED0(int);
void func_00237F10(int);
void func_00237F60(int);
void func_00237FA0(int);
int func_00238C90(int, int);
void func_002396B0(int, int);
void func_002399E0(int);
int func_00240DB0(int);
int func_00240E20(int);
void func_002444B0(int);
void func_00244570(int, int);
void func_00245360(int, int);
void func_002453C0(int, int);
void func_00245520(int *);
int func_00245B00(int);
int func_00245DB0(int, int);
void func_00245E60(int, int, int);
int func_00245F90(int);
void func_00246470(int, int);
void func_00246570(int, int);
void func_00246710(int);
void func_00247080(int);
void func_002479C0(void);
void func_00247A20(void);
void func_00247B20(void);
int func_00247B50(int);
void func_0024A2A0(int, int, int);
void func_0024A430(int, int, int);
void func_0024A5A0(void);
int func_002540D0(int, int);
void func_00255430(int);
void func_002555D0(int);
void func_002576A0(int, int, int, int, int, int);
void func_00258130(void);
void func_00258A40(int);
void func_0025AC60(int, int);
void func_0025E9A0(int, int);
void func_00277B90(void);
unsigned char func_002782C0(void);
int func_002782D0(int);
void func_002786B0(void);
void func_00278760(void);
void func_00278870(void);
void func_0027F980(void);
#endif

#ifndef SW2E_FILE_GEN_280000_C
int func_00285CD0(int, int);
#ifndef SW2E_OWN_PROTO_func_00285D50
void func_00285D50(int, int, int, int);
#endif
void func_002868B0(int, int, unsigned short *, int, int, int);
void func_002872E0(int, int);
void func_002885A0(void);
void func_002885E0(int);
void func_0028A3D0(void);
#ifndef SW2E_OWN_PROTO_func_0028A420
void func_0028A420(int, int, unsigned int *, int);
#endif
void func_0028A510(void);
void func_0028EFC0(int *);
void func_0028F960(unsigned int *);
void func_00290560(int);
void func_002905A0(int);
int func_002905F0(void);
void func_00290630(int);
void func_00290670(int);
int func_002906B0(void);
void func_00290710(int);
void func_00297620(int, int, int, int, int, int);
void func_00298950(int, int, int, int, int, int, int, int);
int func_0029A5C0(int);
int func_0029AB60(int);
void func_0029BDC0(int, int, int, int, int, int, int, int, int);
void func_0029C9B0(int, int, int);
void func_0029C9E0(int, int, int, int);
void func_0029CB90(int, int, unsigned char *);
int func_0029D000(int, int, int);
int func_0029E370(int);
void func_002A5BE0(void);
void func_002A6340(void);
int func_002A64C0(int);
void func_002A6770(int, int);
int func_002A72B0(int, int, int);
void func_002A77F0(void);
void func_002A7870(void);
void func_002A78B0(void);
void func_002A7970(void);
void func_002A79C0(void);
int func_002A7AF0(int, int);
int func_002A7BF0(void);
void func_002A7D90(void);
int func_002A7E30(int);
void func_002A7EC0(void);
void func_002AB450(int, int, int, int);
void func_002B5990(int, int, int, int, int, int, int, int);
void func_002B7BA0(int);
int func_002BC880(int, int, int);
void func_002C1690(int, unsigned char *, int);
int func_002C3260(unsigned char *, int);
int func_002C4030(unsigned char *, int);
#ifndef SW2E_OWN_PROTO_func_002C4AE0
void func_002C4AE0(unsigned int *, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002C5220
int func_002C5220(int, unsigned char *, unsigned char *, int, int);
#endif
int func_002C54F0(int, unsigned char *, unsigned char *, int, int);
void func_002C65C0(int, int, int, int, int, int);
void func_002CA590(int, int *);
int func_002CA640(int, int);
void func_002CAC30(unsigned char *, int);
void func_002CAD60(unsigned char *);
void func_002CAD90(unsigned char *);
void func_002CB4B0(int);
void func_002CB500(int);
int func_002D07A0(int);
void func_002D0DC0(int);
void func_002D67E0(int, int, int, int, int, int);
int func_002D6890(void);
void func_002D6C30(int);
void func_002D7080(int, int);
int func_002D78E0(int);
void func_002D7EE0(int);
void func_002D7F90(void);
void func_002D8160(void);
void func_002D82C0(int, int);
void func_002D8910(int);
int func_002D8C30(int, int);
void func_002D8EE0(int);
int func_002DAE60(unsigned char *, int);
void func_002DB3C0(unsigned int *);
int func_002DB550(void);
void func_002DB580(void);
void func_002DB600(void);
void func_002DB640(void);
int func_002DB750(void);
int func_002DB9F0(void);
void func_002DBAC0(int);
void func_002DD0F0(void);
void func_002DDCF0(void);
void func_002DFEE0(int, int, int, int, int);
void func_002DFF10(int, int, int, int, int);
void func_002DFF40(int, int, int, int, int);
void func_002DFF70(int, int, int, int, int);
void func_002DFFA0(int, int, int, int, int);
void func_002DFFD0(int, int, int, int, int);
void func_002E0540(int);
void func_002E1510(int, int);
void func_002E15A0(int);
void func_002E16A0(int);
void func_002E3CD0(int, int);
void func_002E5C80(int);
void func_002E5D20(void);
void func_002E5DA0(float);
void func_002E5E10(int, int);
void func_002E5ED0(void);
void func_002E6210(void);
void func_002E6370(unsigned int *);
void func_002E6390(void);
void func_002EA950(unsigned int *);
#ifndef SW2E_OWN_PROTO_func_002EFB00
int func_002EFB00(int);
#endif
void func_002EFB70(int);
void func_002EFC40(int);
void func_002F0090(void);
void func_002F03B0(void);
#endif

#ifndef SW2E_FILE_GEN_300000_C
void func_0031F480(void);
void func_0031F720(void);
void func_0031F8B0(void);
void func_0031FA00(void);
void func_0031FB40(void);
void func_0031FDD0(int);
void func_0031FF20(void);
int func_0031FF80(void);
void func_00320450(void);
void func_00320B50(void);
int func_003215F0(void);
void func_00321A20(int, int, int);
void func_003228F0(int, int, int, int, int, unsigned int *);
int func_003238D0(int);
void func_00323E60(unsigned int *);
#ifndef SW2E_OWN_PROTO_func_003241C0
int func_003241C0(int, int, int, int, unsigned int *, unsigned int *, int, unsigned int *, int *);
#endif
void func_003263F0(unsigned int *);
void func_00327190(int, unsigned char *);
int func_0032A040(int, int);
void func_0032B7B0(void);
void func_0032B990(void);
int func_0032BC30(void);
void func_0032CF30(int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_0032D300
void func_0032D300(int, int, int);
#endif
int func_00338030(void);
void func_003380F0(void);
int func_00338190(void);
void func_00338250(void);
int func_003382F0(void);
void func_003383B0(void);
int func_00370570(int *, int);
void func_003710F0(int);
void func_00371310(void);
void func_00371520(void);
int func_00371F00(void);
void func_003737E0(int, int, int, int);
int func_00373DF0(int, int);
int func_00373FB0(int);
int func_003740F0(int);
void func_00374E20(void);
void func_003755E0(void);
void func_00375760(void);
void func_003758F0(void);
int func_00375B00(void);
#ifndef SW2E_OWN_PROTO_func_00375C20
void func_00375C20(int, int, int, int, int);
#endif
int func_00375D90(void);
void func_00376100(int, int, int);
void func_0037E9F0(int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_GEN_380000_C
int func_003748C0(int, int, int);
#ifndef SW2E_OWN_PROTO_func_003821E0
void func_003821E0(int, int, int, int, int, int);
#endif
void func_003835D0(int, int, int, int, int, int);
unsigned int func_00383E00(unsigned int);
void func_00383E40(float, float, float, float *, float *);
int func_00384060(int, int, int);
void func_00384870(int, int);
void func_003849F0(void);
void func_00384A30(void);
void func_00384A60(void);
void func_00384E30(void);
void func_00384E60(int);
void func_003852A0(void);
void func_00386520(int);
void func_00387AC0(void);
void func_00387B70(void);
void func_00387D90(void);
void func_003889B0(int *, int, int);
#ifndef SW2E_OWN_PROTO_func_00389490
int func_00389490(int);
#endif
int func_00389A50(int, int);
#ifndef SW2E_OWN_PROTO_func_00389CD0
int func_00389CD0(int);
#endif
int func_00389D20(int);
int func_00389D90(int);
int func_00389DE0(int, int);
int func_00389F90(int, int, int *);
void func_0038B560(int, unsigned int *);
void func_0038BE90(int);
void func_0038BEC0(int);
void func_0038C6F0(void);
void func_0038C750(unsigned int *);
void func_0038C7D0(int);
int func_0038D040(int, int, int);
int func_0038D070(int, int, int);
int func_0038D0A0(int, int);
int func_0038D0C0(int, int, int);
void func_0038D0F0(void);
void func_0038D120(int);
unsigned int func_0038D140(void);
int func_0038D160(void);
void func_0038D260(int);
void func_0038D2B0(void);
void func_0038D2E0(void);
void func_0038D340(void);
int func_0038DC40(void);
int func_0038DC60(void);
void func_0038DF90(void);
int func_0038E000(void);
void func_0038E710(void);
int func_0038E730(void);
int func_0038E750(void);
int func_0038E770(void);
void func_0038E790(void);
void func_0038E7C0(int);
void func_0038E820(void);
int func_0038E940(int, int);
void func_0038ECF0(void);
void func_0038F6F0(void);
void func_0038FA80(int, int);
int func_0038FAC0(int);
int func_0038FB10(void);
void func_0038FB30(void);
void func_0038FBD0(void);
void func_003907B0(void);
void func_00391390(int);
int func_00394740(void);
int func_00394960(void);
void func_0039A880(int);
int func_0039AFA0(void);
int func_0039B780(void);
void func_0039B920(void);
int func_0039BB80(void);
void func_0039BC20(unsigned int *);
void func_0039C410(void);
void func_0039C8C0(void);
void func_0039CE50(void);
void func_0039D080(void);
void func_0039D130(void);
void func_0039D260(void);
void func_0039D7E0(void);
void func_0039D890(void);
void func_0039D8D0(void);
void func_0039E490(void);
void func_0039E8C0(int);
void func_0039EF80(int);
void func_0039F0F0(void);
int func_0039F7E0(void);
void func_0039F840(void);
void func_0039F880(void);
void func_0039F960(void);
void func_0039F9F0(int);
void func_0039FA40(unsigned int *, unsigned int *);
void func_003A2BA0(void);
void func_003A2F10(void);
void func_003A32C0(void);
void func_003A34C0(void);
void func_003A3860(int, int);
void func_003A3980(int);
void func_003A4990(int);
void func_003A4BC0(void);
void func_003A4C50(int);
void func_003A5010(void);
void func_003A54A0(int);
void func_003A5650(int);
void func_003A5C40(int);
void func_003A6110(int, int);
void func_003A6FE0(void);
void func_003A7C70(void);
void func_003A7ED0(void);
void func_003A8B00(void);
void func_003A8D10(void);
int func_003A8DC0(void);
void func_003A9510(int *, int, int);
void func_003AA920(void);
unsigned char func_003AB4F0(int);
void func_003AB800(void);
int func_003ABAB0(int);
int func_003AC380(int, int);
int func_003AC430(int);
int func_003AC510(int, int);
int func_003AC650(int, int);
int func_003AC970(int, int);
int func_003ACA10(int, int);
void func_003ACC90(void);
void func_003AE2D0(void);
void func_003AE420(void);
int func_003AE790(void);
int func_003AE840(int);
void func_003AE9F0(int, unsigned int *, int);
int func_003AF2A0(int);
void func_003AF3A0(int, int);
void func_003AF500(void);
int func_003AF9F0(void);
int func_003BB060(int);
void func_003BFC30(unsigned int *, int, int);
void func_003BFCF0(unsigned int *);
int func_003C5760(void);
int func_003C7550(void);
int func_003CE430(void);
int func_003CE5F0(void);
int func_003CE670(void);
int func_003CE6F0(void);
int func_003CE770(void);
int func_003CE7F0(void);
int func_003CE870(void);
int func_003CE8F0(void);
int func_003CE970(void);
int func_003CE9F0(void);
int func_003CEAB0(void);
int func_003CEBF0(void);
int func_003CECA0(void);
int func_003CF030(void);
int func_003CF140(void);
int func_003CF6D0(void);
int func_003CF7F0(void);
int func_003CF940(void);
int func_003CFDA0(void);
int func_003CFF70(void);
#ifndef SW2E_OWN_PROTO_func_003D4600
void func_003D4600(int, int, int, int, int, int);
#endif
void func_003D94D0(int);
void func_003D9ED0(int, int);
void func_003E4BE0(void);
int func_003E7E60(void);
int func_003E7EC0(int, int, int);
int func_003E7FA0(int);
void func_003ED680(void);
int func_003F1070(int);
int func_003F1160(int);
int func_003F13E0(void);
int func_003F1400(int);
void func_003F1580(void);
int func_003F15C0(unsigned int *);
void func_003F1810(void);
int func_003F1A30(unsigned int *);
int func_003F1B50(unsigned int *);
int func_003F1F10(unsigned int *);
int func_003F2780(unsigned int *);
int func_003F2950(unsigned int *);
#endif

#ifndef SW2E_FILE_GROUND_C
float func_002E38D0(float *);
void func_002E3B50(unsigned char *, unsigned char *);
void func_002E3D90(unsigned char *);
#endif

#ifndef SW2E_FILE_GS_PACKET_C
unsigned char *func_00104250(int);
void func_00104520(unsigned char *);
unsigned char *func_00104560(void);
#ifndef SW2E_OWN_PROTO_func_00104600
void func_00104600(unsigned char *, unsigned char *, unsigned int, int, int, int, int, int, int, int);
#endif
void func_001046E0(unsigned char *, int);
void func_00104860(unsigned char *);
unsigned long long func_00104910(unsigned char *, unsigned char *, int, int, int, int);
unsigned long long func_00104A60(unsigned char *, unsigned char *, int);
unsigned long long func_00104AC0(unsigned char *, int, int);
unsigned long long func_00104B30(unsigned char *, int);
unsigned long long func_00104B90(unsigned char *, unsigned char *, int, int);
unsigned long long func_00104CA0(unsigned char *, int);
unsigned long long func_00104D00(unsigned char *, int, int);
unsigned long long func_00104E70(unsigned char *, int, int, int);
unsigned long long func_00104ED0(unsigned char *, int, int);
unsigned long long func_00104F20(unsigned char *, int, int, int, int);
void func_00104F60(unsigned char *, int, int);
void func_00105020(unsigned char *, unsigned int);
void func_001050B0(unsigned char *);
void func_001050D0(unsigned char *);
unsigned char *func_001050F0(void);
unsigned char *func_00105190(void);
void func_00105230(unsigned char *, int);
void func_001052E0(unsigned char *, int);
void func_00105390(unsigned char *);
void func_001053E0(unsigned char *);
unsigned char *func_00105410(void);
void func_001054B0(unsigned char *, int);
void func_00105560(unsigned char *);
void func_001055E0(unsigned char *);
unsigned char *func_00105620(void);
void func_001056C0(unsigned char *, int);
void func_00105770(unsigned char *);
void func_001057F0(unsigned char *, unsigned long long, int);
unsigned char *func_00105860(unsigned long long, int);
void func_00105900(unsigned char *, int);
void func_001059B0(unsigned char *);
void func_00105A30(unsigned char *, unsigned long long, int);
void func_00105AB0(unsigned char *, unsigned long long, int);
unsigned char *func_00105B40(unsigned long long, int);
void func_00105BE0(unsigned char *, int);
void func_00105C90(unsigned char *);
void func_00105D10(unsigned char *);
void func_00105D50(unsigned char *, unsigned long long);
void func_00105DA0(unsigned char *);
unsigned char *func_00105E10(void);
void func_00105EB0(unsigned char *, int);
void func_00105F70(unsigned char *);
void func_00105F90(void);
void func_001061C0(void);
void func_001062F0(void);
#endif

#ifndef SW2E_FILE_GS_PASSES_C
unsigned int *func_00229340(unsigned int *, int, int);
void func_002E5300(void);
void func_002E5B00(int, unsigned int, int, int, int, int, int, int, int, int);
void func_002E7BA0(void);
void func_002E7BF0(unsigned int);
void func_002E7D00(unsigned int *, unsigned int *);
void func_002E7FC0(int);
#endif

#ifndef SW2E_FILE_HEAP_C
void *func_00102A80(void);
void func_00102AE0(unsigned char *, unsigned int);
void func_00102B60(void *);
void func_00102B80(void);
void *func_00102BD0(unsigned int *);
unsigned char *func_00102D30(unsigned int);
unsigned char *func_00102DB0(int, unsigned int);
void func_00102E70(void *, void *);
void func_00102EC0(unsigned char *);
unsigned char *func_00102FC0(void);
int func_00103000(unsigned int);
void func_00103020(void);
void func_00103060(void);
#endif

#ifndef SW2E_FILE_HIT_COUNTER_C
void func_00269DF0(int);
#endif

#ifndef SW2E_FILE_HIT_COUNTER2_C
void func_0026CCD0(int);
#endif

#ifndef SW2E_FILE_HUD_BANNER_ANIM_C
void func_001F7980(void);
#endif

#ifndef SW2E_FILE_HUD_DIAL_C
#ifndef SW2E_OWN_PROTO_func_001FAA60
void func_001FAA60(int);
#endif
void func_0024B790(unsigned char *);
void func_0025CD80(unsigned char *, int);
void func_002622C0(unsigned char *, unsigned char *);
void func_00263AD0(int);
void func_00264840(int);
#endif

#ifndef SW2E_FILE_HUD_PANEL_UPDATE_C
void func_0025EE30(unsigned char *, unsigned char *);
#endif

#ifndef SW2E_FILE_INT_LIST_C
void func_00364E40(void *, int);
int func_00364E70(void *, int);
void func_00364F00(void *, int, int);
void func_00364FA0(void *, int);
void func_00364FF0(void *, int, int);
int func_00365030(void *, int);
int func_00365050(void *);
int func_00365060(void *);
int func_003650D0(void *);
int func_00365170(void *, int);
void func_003651F0(void *, int);
void func_00365230(void *);
int func_003653D0(void *);
void func_003653F0(void *, int *, int);
#endif

#ifndef SW2E_FILE_IOP_BOOT_C
void func_00106420(void);
void func_00106490(void);
void func_00106630(void);
void func_00106700(void);
#endif

#ifndef SW2E_FILE_IPU_PICTURE_C
unsigned int func_00143970(void);
void func_001439E0(unsigned int, unsigned int);
void func_00143A40(unsigned int, int);
void func_00143AB0(void *);
int func_00143B50(int);
void func_00143BE0(void *);
void func_00143C90(void);
void func_00143CC0(void *, int);
void func_00143D60(void *);
void func_00143DA0(void *, unsigned char *, int);
void func_00143F50(void);
void func_00143FB0(void);
void func_00143FF0(void);
#endif

#ifndef SW2E_FILE_ITEM_GLOW_C
int func_0024BC60(int);
void func_0024BCA0(void);
void func_0024BE90(void);
void func_0024BF20(void);
void func_0024C070(unsigned char *, int);
void func_0024C0D0(unsigned char *);
void func_0024C240(float);
void func_0024D070(int, unsigned int *);
void func_0024D110(float, int);
void func_0024D200(float, int);
void func_0024D2D0(short, short, short, unsigned char *);
void func_0024D380(int, int);
void func_0024D3A0(int, unsigned char *, int);
void func_0024E3C0(float, int, unsigned int *);
void func_0024E440(void);
unsigned char *func_0024E4B0(unsigned char *);
void func_0024E550(unsigned char *);
unsigned char *func_0024E5C0(unsigned int *);
unsigned char *func_0024E660(void);
void func_0024E6D0(unsigned char *);
void func_0024EA80(void);
void func_0024F850(unsigned int);
#endif

#ifndef SW2E_FILE_ITEM_MODELS_C
void func_002AAC50(unsigned char *, int, int, int, int, int, int);
void func_002AAD40(unsigned char *, int, int, int, int, int);
int func_002AB820(int, int);
float func_002AB900(int, int);
int func_002ABA70(int, int);
void func_002AD4C0(void);
void func_002AD610(void);
void func_002AD690(void);
unsigned int func_002AD700(int);
void func_002AD760(int, unsigned char **);
void func_002AD8B0(unsigned char **);
void func_002AD920(unsigned char *, int);
void func_002AD960(unsigned char *);
void func_002AD9A0(unsigned char **);
#endif

#ifndef SW2E_FILE_ITEM_PIECES_C
void func_002CFB80(int, unsigned char *, int, int, int, unsigned char *, int);
void func_002CFF20(int, int, int, int, int, int, int, unsigned char *, int, int);
void func_002CFF50(int, int, int, int, int, int, int, unsigned char *, int, int, int);
void func_002CFF90(int, int, int, int, int, int, int, unsigned char *, int, int, int, int);
void func_002CFFD0(int, int, int, int, int, int, int, unsigned char *, int, int, int, int);
void func_002D3490(int, int, int, int, int, int, int, int, int, unsigned char, int);
void func_002D37C0(int, int, int, int, int, int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_002D5C90
void func_002D5C90(float, int, int, int, int, int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002D5CB0
void func_002D5CB0(float, int, int, int, int, int, int, int, int);
#endif
void func_002D73D0(unsigned char *);
int func_002D7630(unsigned char *);
int func_002DBBB0(unsigned char *, int);
int func_002DBCE0(float, unsigned char *);
void func_002DC3D0(unsigned char *);
void func_002DC650(unsigned char *, int, float *);
void func_002DC770(unsigned char *, float *);
void func_002DCAF0(float, unsigned char *);
void func_002DCCA0(unsigned char *);
int func_002DCE20(float, unsigned char *);
#endif

#ifndef SW2E_FILE_JAPAN_MAP_C
void func_003A4E20(void);
void func_003A4F00(void);
void func_003A5240(void);
void func_003A5320(const unsigned char *, int);
void func_003A5360(unsigned char *, int);
void func_003A5BA0(void);
void func_003A5BE0(void);
void func_003A5C10(void);
void func_003A5FA0(int, int, int, int);
unsigned char func_003A60F0(unsigned int);
void func_003A61F0(int, int, int);
void func_003A6270(int, int, int);
void func_003A6380(int, int);
unsigned long long func_003A63D0(int);
void func_003A64A0(int, int, int, int);
void func_003A70D0(void);
void func_003A7360(void);
void func_003A78E0(int, int, int);
void func_003A7A10(void);
void func_003A7AC0(void);
void func_003A7B60(void);
#ifndef SW2E_OWN_PROTO_func_003A7BF0
void func_003A7BF0(int, unsigned char);
#endif
void func_003A7C10(void);
void func_003A7D90(void);
void func_003A7DA0(int, int);
void func_003A7E10(void);
void func_003A7FF0(int);
void func_003A8000(int);
void func_003A8030(int);
void func_003A80A0(int);
void func_003A80B0(int, int);
void func_003A80F0(int, int);
void func_003A8460(int, int, int);
void func_003A86F0(int);
void func_003A89F0(int);
int func_003A8AD0(int);
void func_003A8B90(void);
void func_003A9010(int);
void func_003A9030(int);
void func_003A9060(int);
void func_003A9070(int);
void func_003A90D0(int);
void func_003A90E0(int, int, int);
void func_003A9110(void);
void func_003A9170(void);
void func_003A91F0(void);
void func_003A92D0(void);
void func_003A93A0(int);
void func_003A93B0(int, int, int);
void func_003A9440(void);
int func_003A9460(void);
int func_003A9480(int);
void func_003A94D0(void);
void func_003A9610(void);
int func_003A9640(int);
int func_003A9700(int, int *);
void func_003A99B0(int, int);
void func_003A99E0(int);
void func_003A9A30(int, int);
void func_003A9AF0(int);
int func_003A9BA0(void);
int func_003AACB0(void);
int func_003AB200(int, int);
void func_003AC340(void);
int func_003AE820(void);
void func_003AEC60(void);
void func_003AF1B0(void);
void func_003AF1D0(void);
void func_003AF8D0(void);
#endif

#ifndef SW2E_FILE_KO_COUNTER_C
void func_00266370(int);
int func_00271C40(float, unsigned char *, int);
void func_00274550(void);
void func_0027A080(float, unsigned char *, int, int);
#ifndef SW2E_OWN_PROTO_func_0027B350
int func_0027B350(float, unsigned char *, unsigned char *);
#endif
#endif

#ifndef SW2E_FILE_MAIN_C
void func_00100260(void);
void func_00100500(void);
int func_001005A0(void);
void func_001014D0(int);
void func_00106750(void);
void func_001067D0(void);
void func_00106810(void);
void func_00117E50(void);
void func_00117E90(void);
#endif

#ifndef SW2E_FILE_MAP_LAYERS_BULLETS_C
void func_001ACA70(unsigned char *, unsigned char *, float *, float *, unsigned char *);
void func_001AD0F0(float, unsigned char *);
int func_001AE230(unsigned char *, unsigned char *, float *, float *);
void func_001AE3D0(float, unsigned char *);
#endif

#ifndef SW2E_FILE_MAP_OBJ_DEBRIS_C
int func_002DF230(float, unsigned char *);
void func_002DF7C0(unsigned int, unsigned int, unsigned int, unsigned int);
void func_002E0080(unsigned char *);
void func_002E05C0(unsigned char *, unsigned char *, unsigned int);
void func_002E0720(unsigned char *);
void func_002E0AB0(unsigned char *, unsigned char *);
void func_002E0ED0(unsigned char *);
void func_002E11D0(unsigned char *);
void func_002E1700(unsigned char *);
#endif

#ifndef SW2E_FILE_MAP_OBJ_MARKS_C
void func_00246C60(unsigned char *, unsigned int, unsigned int);
void func_00246E70(unsigned char *, float *);
void func_002470E0(unsigned char *, unsigned int, unsigned int);
int func_00247B90(float, int, float *, unsigned char *);
int func_00247E10(float *, float *);
void func_002493B0(int, int, int);
void func_00249810(int, int, int);
void func_00249AF0(int, int, int);
int func_00249D80(int, unsigned char *, int, int);
void func_0024AF80(unsigned int, int, int, float *, unsigned int);
void func_0024C5C0(float);
void func_0024CA80(void);
#endif

#ifndef SW2E_FILE_MC_STATE_C
void func_0022D590(int);
void func_0022D5D0(int);
void func_0022DD50(void);
int func_0022DD60(void);
void func_0022DD70(int);
void func_0022DE50(const void *);
#endif

#ifndef SW2E_FILE_MENU_WINDOWS_CAMS_C
#ifndef SW2E_OWN_PROTO_func_0029BEC0
void func_0029BEC0(void *, unsigned char *, unsigned char, unsigned char, unsigned char *);
#endif
void func_0029C140(unsigned int, unsigned char, int);
void func_0029C2D0(unsigned int, unsigned char, int);
void func_0029C460(void *, void *, unsigned char, int, unsigned char *);
void func_0029C690(unsigned char *, unsigned char *, int);
void func_0029C800(int, unsigned char *, unsigned char *);
void func_0029C8B0(unsigned char *);
void func_0029C930(unsigned char *);
void func_0029D430(int, int, int, int, unsigned char *, int);
void func_0029D4B0(int, int, int, int, unsigned char *);
void func_0029D520(int, unsigned char *, unsigned char *, void *);
void func_0029E070(unsigned char *, float *);
void func_0029E3C0(unsigned char *, unsigned char);
void func_0029EC70(float, int *);
void func_0029EE20(unsigned char *, unsigned char *, unsigned char *);
void func_002A5D70(unsigned int, unsigned char *, int);
void func_002A63E0(int, unsigned char *, int, int);
int func_002A6430(void);
#endif

#ifndef SW2E_FILE_MISC_DRAW_HITS_C
int func_0016D780(float, float, float *, float *, float *);
void func_0017CCE0(unsigned char *);
int func_00258AC0(unsigned char *);
#endif

#ifndef SW2E_FILE_MISC_PARTS37_C
void func_002EF360(unsigned int, unsigned int, void *, unsigned int, unsigned char, unsigned char);
void func_002EFA70(unsigned char *, unsigned int *);
void func_002EFC80(unsigned char *);
void func_002F00F0(int, int);
int func_002F0490(unsigned char *);
void func_002F04D0(unsigned char *);
void func_00320120(void);
void func_0036F9D0(unsigned int, unsigned int, unsigned int);
void func_0036FAE0(unsigned int, unsigned int);
void func_003764B0(void);
void func_003765C0(void);
void func_00381CA0(int, int, int, int, int);
void func_00383A80(int, unsigned int, int, int, int, int, int, int);
void func_0039AD50(int);
void func_0039EFB0(int);
void func_003A53A0(unsigned char *, int, int, int);
void func_003B4180(int, int, int, int, int *, unsigned short *, unsigned char *, int);
void func_003BC150(void);
#endif

#ifndef SW2E_FILE_MISC_PARTS4_C
void func_0026FF00(int);
void func_002705B0(int);
int func_002EC150(void);
void func_003D5F60(int, int, int, int, int);
#endif

#ifndef SW2E_FILE_MISC_SMALL_C
void func_001C3890(float *, int *);
unsigned char *func_001EE150(unsigned char *);
unsigned int *func_00208470(unsigned int *);
void func_0036EB40(unsigned int, unsigned int);
#endif

#ifndef SW2E_FILE_MISC_STEPS_C
void func_001C4D10(unsigned char *, float *);
#ifndef SW2E_OWN_PROTO_func_00229A40
unsigned int *func_00229A40(unsigned int *);
#endif
int func_002BCC00(unsigned char *, int);
void func_003DDFB0(int, int, int, int, int);
#endif

#ifndef SW2E_FILE_MODEL_C
void func_00147780(void *);
void func_001477A0(void *);
void func_001477C0(void *);
void func_001477E0(unsigned int *, unsigned int *);
void func_00147980(unsigned int *);
void func_001479C0(unsigned int *, void *);
void func_001479D0(float, void *, float *);
void func_00147BB0(void *);
void func_00147BD0(unsigned char *, unsigned char **);
unsigned int func_00147BF0(unsigned char **);
unsigned int func_00147C00(unsigned char **, int);
unsigned char *func_00147C50(unsigned char **, int);
unsigned int func_00147CD0(unsigned char **, int);
void func_00147D20(unsigned int *);
unsigned long long func_00147D30(unsigned int *, void *, unsigned int, unsigned int);
void func_00147F40(unsigned int *);
void func_00147F70(void *, int);
void func_00148070(void *, int);
void func_00148130(void *);
void func_00148150(void *);
void func_001482F0(unsigned int *, void *, unsigned long long);
void func_00148370(void *);
void func_001483B0(void *);
void func_001483F0(void *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void func_00148420(void *, unsigned char *);
void func_00148460(void *);
void func_001484E0(void *);
void func_001485A0(void *);
void func_001485C0(unsigned char *, int, int);
void func_00148660(unsigned char *);
void func_001486A0(unsigned char *);
void func_00148700(unsigned int *);
void func_00148790(void *, void *, void *);
void func_001489F0(void *, void *);
void func_00148AB0(void *, unsigned int);
void func_00148B60(void *, int, int);
void func_001491B0(void *);
void func_001492A0(void *, void *, unsigned char, int);
void func_001493B0(void *, void *, void *, unsigned char, int, int);
void func_001494F0(void *);
void func_00149590(void *, unsigned char *, unsigned char *, void *);
void func_00149620(void *, void *, void *);
void func_00149720(void *);
void func_00149730(void *, char, int);
void func_0014D390(void *, char);
void func_0014D3B0(void *);
void func_0014D560(void *, char, int);
void func_0014D6C0(void *);
void func_0014D7E0(float, void *, void *, unsigned int, unsigned int);
void func_0014D9A0(float, void *, void *);
void func_0014D9E0(float, float, float, float, float, float, void *, void *, int, int);
void func_0014DFC0(float, void *, void *, unsigned char **, int);
void func_0014E380(void *);
void func_0014F0C0(void *);
void func_0014F0E0(void *, unsigned int);
void func_0014F350(float *, const float *, const float *);
void func_0014F4B0(void *, const float *, const float *, const float *, const unsigned char *);
void func_0014F850(unsigned char *);
void func_0014F8B0(unsigned int *, void *);
void func_0014F950(unsigned char *);
void func_0014F970(unsigned char *);
void func_0014FA50(unsigned char *);
void func_0014FB30(unsigned char *, unsigned char *, void *);
void func_0014FC40(const unsigned int *);
void func_0014FCA0(unsigned char *, void *);
void func_0014FCB0(unsigned char *);
void func_0014FE00(void);
void func_0014FEB0(void);
void func_0014FF60(unsigned char *);
void func_001500E0(unsigned int);
void func_001501C0(void);
void func_00150290(unsigned char *, const float *, unsigned int);
void func_001505B0(unsigned char *, const float *);
#endif

#ifndef SW2E_FILE_MODEL_CACHE_C
void func_0020DF20(unsigned int, int, unsigned int *);
unsigned int func_0020DF70(unsigned int, unsigned int *);
void func_0020DFA0(unsigned int *);
void func_0020DFC0(unsigned int, int);
unsigned int func_0020DFE0(int);
void func_0020E030(void);
void func_0020E080(void);
int func_0020E140(void);
int func_0020E170(void);
int func_0020E1A0(void);
int func_0020E1F0(void);
int func_0020E440(unsigned int);
int func_0020E480(void);
int func_0020E4B0(void);
void func_0020E4E0(void);
void func_0020E520(void);
void func_0020E540(void);
void func_0020E570(void);
#ifndef SW2E_OWN_PROTO_func_0020E5A0
void func_0020E5A0(unsigned char);
#endif
unsigned char *func_0020E8B0(void);
void func_0020E960(int, int);
void func_0020E9D0(int);
void func_0020EA40(void);
void func_0020EB10(unsigned int);
void func_0020EB40(void);
void func_0020EB60(int, int, int);
void func_0020EBB0(void);
void func_0020EBE0(int);
void func_0020EC20(void);
unsigned char *func_0020EC50(int);
void func_0020EC70(void);
void func_0020ECA0(int);
void func_0020F130(void);
void func_0020F190(void);
void func_0020FCF0(unsigned char *, int);
unsigned char *func_0020FE60(unsigned char *, unsigned int);
void func_0020FEB0(void);
void func_0020FF60(unsigned char *);
void func_0020FFB0(unsigned char *);
float func_00210E50(void);
void func_00213F40(int);
void func_00214F40(void);
void func_00214F90(void);
unsigned char func_00215450(void);
unsigned char *func_00215460(unsigned int);
void func_00215520(unsigned char *, unsigned short *);
#endif

#ifndef SW2E_FILE_MODEL_MANAGER_C
void func_001BC8C0(void);
void func_001BCE60(void);
void func_001BCF00(void);
int func_001BD150(int);
int func_001BD180(int, int, int, int);
int func_001BD2C0(int);
void func_001BD540(void);
int func_001BD5D0(int);
int func_001BD6D0(int, int);
int func_001BD7F0(int, int);
int func_001BD9B0(int, int);
int func_001BDAE0(int, int, int);
int func_001BDDB0(int, int);
void func_001BE030(void);
void func_001BE040(void);
void func_001BE0F0(int);
void func_001BE1A0(void);
unsigned char *func_001BE4F0(void);
unsigned char *func_001BE540(void);
unsigned char *func_001BE590(void);
unsigned char *func_001BE5E0(void);
unsigned char *func_001BE630(void);
unsigned char *func_001BE680(void);
unsigned char *func_001BE6D0(void);
unsigned char *func_001BE720(void);
unsigned char *func_001BE770(void);
float func_001BE7C0(float, float);
unsigned short func_001BE870(int);
unsigned short func_001BE890(int);
unsigned int func_001BE8B0(int);
unsigned int func_001BE8D0(int);
unsigned int func_001BE8F0(int);
unsigned int func_001BE910(int);
#ifndef SW2E_OWN_PROTO_func_001BE930
unsigned int func_001BE930(int);
#endif
void *func_001BE950(int);
unsigned int func_001BE970(int);
unsigned short func_001BE990(int);
unsigned short func_001BE9B0(int);
unsigned char func_001BE9D0(int);
unsigned char func_001BE9F0(int);
#ifndef SW2E_OWN_PROTO_func_001BEA10
unsigned char func_001BEA10(int);
#endif
#ifndef SW2E_OWN_PROTO_func_001BEA30
unsigned char func_001BEA30(int);
#endif
#ifndef SW2E_OWN_PROTO_func_001BEA50
unsigned char func_001BEA50(int);
#endif
#ifndef SW2E_OWN_PROTO_func_001BEA70
unsigned char func_001BEA70(int);
#endif
#ifndef SW2E_OWN_PROTO_func_001BEA90
unsigned char func_001BEA90(int);
#endif
#endif

#ifndef SW2E_FILE_MOTION_MANAGER_C
void func_0017C4A0(void);
void func_0017C5C0(void);
void func_0017C640(void);
int func_0017C6D0(int, int, int);
int func_0017C7D0(unsigned int);
void func_0017C970(void);
int func_0017CA20(int);
int func_0017CA50(int, int);
int func_0017CC40(int, int);
#endif

#ifndef SW2E_FILE_MOTION_MISC_C
void func_0017C0D0(unsigned int *);
void func_0017C120(unsigned int *, unsigned int);
void func_0017C230(unsigned int *);
int func_0017C320(unsigned int *, unsigned int *);
void func_0017C3E0(int);
#endif

#ifndef SW2E_FILE_MOTION_VIEWER_C
int func_003E8160(int);
void func_003E8320(int, int, unsigned char, int, int);
void func_003E8430(int);
void func_003E8470(int);
void func_003E84B0(int);
void func_003E8520(void);
void func_003E8560(void);
void func_003E8770(void);
void func_003E8820(int);
void func_003E89D0(unsigned char *);
void func_003E8AA0(unsigned char *);
void func_003E8B80(unsigned char *);
void func_003E8C60(unsigned char *, int);
void func_003E8E00(unsigned char *);
void func_003E8FE0(unsigned char *);
void func_003E9120(unsigned char *);
void func_003E9250(unsigned char *);
void func_003E9380(unsigned char *);
#endif

#ifndef SW2E_FILE_MOVIE_C
void func_00116610(void);
void func_00116850(int);
void func_00116930(int);
void func_00116960(void);
void func_001169C0(void);
void func_00116A00(unsigned int *);
int func_00116AC0(void);
int func_00116B20(void);
void func_00116B40(void *);
void func_00116DB0(int);
unsigned short func_00116FA0(unsigned short);
void func_00116FB0(void);
#endif

#ifndef SW2E_FILE_OBJ_ACTION_C
unsigned char func_0027E460(int);
void func_0027E470(void);
void *func_0027E5F0(int);
void func_0027E610(int);
void *func_0027E660(unsigned char *);
void func_0027E6A0(unsigned char *);
void func_0027E6E0(unsigned char *, int, int);
void func_0027E730(unsigned char *, int);
void func_0027E800(unsigned char *, int);
#ifndef SW2E_OWN_PROTO_func_0027E8C0
void *func_0027E8C0(int, unsigned char);
#endif
#ifndef SW2E_OWN_PROTO_func_0027E990
void *func_0027E990(unsigned char, unsigned char *, unsigned char);
#endif
int func_0027EA10(int);
int func_0027EA70(unsigned int, unsigned char *, unsigned int);
int func_0027EB10(int, unsigned int);
int func_0027EC40(int, unsigned int);
int func_0027ED90(int, unsigned char);
int func_0027EE00(int, unsigned char);
void func_0027EF30(int);
void func_0027EFE0(int, unsigned char);
int func_0027F0C0(int);
unsigned char *func_0027F120(int);
unsigned int func_0027F140(int);
#ifndef SW2E_OWN_PROTO_func_0027F160
void func_0027F160(int, unsigned char);
#endif
void func_0027F250(int, int);
float func_0027F2B0(void);
void func_0027F2C0(void);
void func_0027F430(void);
void func_0027F460(void);
void func_0027F5D0(void);
void func_0027F6D0(unsigned int *);
void func_0027F800(void);
#endif

#ifndef SW2E_FILE_OBJ_BREAKUP_C
void func_002DCFA0(unsigned char *);
int func_002DD130(unsigned char *, int);
int func_002DD8D0(float, unsigned char *);
int func_002DDD30(unsigned char *, int);
int func_002DE5D0(float, unsigned char *);
int func_002DEA00(float, unsigned char *);
void func_002DEB50(unsigned char *);
void func_002DED90(unsigned char *, int);
float func_002DF010(float);
float func_002DF090(float);
int func_002DF100(unsigned char *);
#endif

#ifndef SW2E_FILE_OBJ_CLASS_SLOTS_C
unsigned int func_00246B70(unsigned char *, int);
void func_00246BB0(unsigned char *);
int func_00246BE0(float, unsigned char *);
unsigned int func_00246C20(unsigned char *, int);
void func_00246C40(unsigned char *);
int func_002BEBC0(unsigned char *);
void func_002DBCC0(unsigned char *);
int func_002DC600(float, unsigned char *);
void func_002DCE00(unsigned char *);
void func_002DD8B0(unsigned char *);
void func_002DE5B0(unsigned char *);
unsigned int func_002DE980(unsigned char *, int);
void func_002DE9D0(unsigned char *);
unsigned int func_002DED50(unsigned char *, int);
void func_002DED70(unsigned char *);
void func_002DF220(unsigned char *);
void func_002DF750(unsigned char *);
int func_00341F90(unsigned char **);
int func_0034AF30(unsigned char *, int, int);
#endif

#ifndef SW2E_FILE_OBJ_EFFECTS_C
unsigned int *func_002AE090(unsigned int *);
unsigned int *func_002AE150(unsigned int *);
unsigned int func_002AE170(void);
void func_002AE1F0(unsigned int);
void func_002AEBB0(void);
unsigned int func_002AED00(float, int, unsigned int *, int);
#ifndef SW2E_OWN_PROTO_func_002AEE00
void func_002AEE00(unsigned int, char);
#endif
void func_002AF070(unsigned int);
int func_002AF0F0(int);
void func_002AF120(unsigned int);
void func_002AF1B0(void);
void func_002AF340(int, float *);
void func_002AF470(int, unsigned char *, unsigned char *, unsigned char *);
#endif

#ifndef SW2E_FILE_OFFICER_SORT_C
void func_003EEDD0(void);
void func_003EEE40(void);
void func_003EEF50(void);
int func_003EF070(void);
int func_003EF0D0(int);
void func_003EF3E0(int *, int);
void func_003EF550(int *, int);
int func_003EF570(int, int);
void func_003EF5B0(int *, int);
int func_003EF5D0(int, int);
void func_003EF610(int *, int);
int func_003EF630(int, int);
void func_003EF670(int *, int);
int func_003EF690(int, int);
void func_003EF6D0(int *, int);
int func_003EF6F0(int, int);
void func_003EF730(int *, int);
int func_003EF750(int, int);
void func_003EF790(int *, int);
int func_003EF7B0(int, int);
void func_003EF7F0(int *, int);
int func_003EF810(int, int);
void func_003EF850(int *, int);
int func_003EF870(int, int);
void func_003EF8B0(int *, int);
int func_003EF8D0(int, int);
void func_003EF910(int *, int);
#endif

#ifndef SW2E_FILE_PAD_C
int func_00103090(int);
void func_00103430(void *);
void func_00103510(void *);
#ifndef SW2E_OWN_PROTO_func_00103630
void func_00103630(int, int, int, unsigned short);
#endif
void func_001036B0(int, int);
void func_00103770(int, int);
int func_001037F0(int);
void func_00103800(void);
void func_001038D0(void);
void func_00103D90(int);
void func_00103E60(int);
void func_00103F30(void);
void func_00103FA0(void);
int func_00104030(void);
void func_00104040(void);
void func_001040D0(void);
unsigned int func_00104130(int);
unsigned int func_001041B0(int);
#endif

#ifndef SW2E_FILE_PANEL_DRAWS_C
void func_003D4500(int, int, int, int, int, int, int, int, int, unsigned char);
void func_003D5080(int, int, int, int, unsigned char);
void func_003D54C0(void);
void func_003D6510(void);
void func_003DAF70(void);
void func_003DDBD0(int, int, int, int, int, int, int, unsigned char *, int, int);
void func_003DE580(void);
void func_003DF5C0(int, int, int, unsigned int *, unsigned int *);
unsigned int func_003E1930(float, unsigned char *, unsigned int *);
void func_003E3520(int, int, int, int, int, int, unsigned int, int);
void func_003E3770(int, int, int, int, int, int, int, int);
void func_003E3ED0(int, int, int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_PRELOAD_C
void func_00279240(void);
int func_00279380(unsigned int, int);
int func_00279450(int, int);
int func_002795A0(unsigned int);
int func_00279620(unsigned int);
void func_002796A0(unsigned int);
void func_002798B0(int);
void func_00279A10(void);
void func_00279B20(void);
void func_00279B60(unsigned char *, unsigned char *);
void func_00279C50(unsigned char *, unsigned char *);
void func_00279D40(unsigned char *, unsigned char *);
void func_00279E30(unsigned char *, unsigned char *);
unsigned char *func_00279F20(int *, unsigned char *);
unsigned char *func_00279FB0(int *);
unsigned char *func_00279FF0(int);
void func_0027A010(void);
#endif

#ifndef SW2E_FILE_RIGID_BODY_C
void func_002BA140(float *, float *, float *);
void func_002BA300(float *, float *);
void func_002BA3E0(float *, float *);
void func_002BA5A0(float *, float *, float *);
float func_002BA5E0(unsigned char *, float *, float *);
unsigned char *func_002BA790(unsigned char *);
unsigned char *func_002BA8B0(unsigned char *);
void func_002BA9E0(float, unsigned char *, float *, float *);
void func_002BAE40(float, unsigned char *);
int func_002BAF90(float, unsigned char *, float *);
void func_002BB1C0(unsigned char *, float *);
void func_002BB270(unsigned char *, float *, float *);
void func_002BB490(unsigned char *, unsigned char *);
float func_002BB500(unsigned char *);
float func_002BB590(unsigned char *);
void func_002BB5E0(unsigned char *, float *);
float func_002BB6A0(unsigned char *, float *, float *);
float func_002BB7E0(float *, float *);
float func_002BB8B0(unsigned char *);
float func_002BB900(unsigned char *);
void func_002BB960(unsigned char *, float *);
void func_002BBA20(float *, float *, float *);
void func_002BBDB0(float, unsigned char *, float *);
void func_002BC3B0(float, unsigned char *, unsigned char *);
unsigned char *func_002BD220(unsigned char *);
unsigned int *func_002BD770(float, unsigned char *, float *, float *);
#endif

#ifndef SW2E_FILE_ROPE_MISC_C
void func_002E9840(unsigned char *);
void func_002E9B70(unsigned char *);
void func_002E9FA0(unsigned char *, unsigned char *, unsigned char *, float *);
void func_002EAB50(void);
int func_002EB270(unsigned char *, float *);
int func_002EB5F0(unsigned char *, float *);
void func_002ECB80(int);
unsigned char *func_002EE530(void);
unsigned char *func_002EE540(void);
unsigned char *func_002EE550(void);
unsigned char *func_002EE560(void);
unsigned char *func_002EE570(void);
unsigned char *func_002EE580(void);
unsigned char *func_002EE590(void);
unsigned char *func_002EE5A0(void);
unsigned char *func_002EE5B0(void);
unsigned char *func_002EE5C0(void);
unsigned char *func_002EE5D0(void);
unsigned char *func_002EE5F0(void);
unsigned char *func_002EE600(void);
void func_002EF150(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, unsigned char, unsigned char, unsigned char);
void func_002EF180(unsigned int);
void func_002EF200(unsigned int, unsigned int, int, void *, unsigned int, unsigned char, unsigned char, unsigned char);
void func_002EF300(unsigned int, void *, unsigned int, unsigned char, unsigned char);
void func_002EF330(unsigned int, void *, unsigned int, unsigned char, unsigned char, unsigned char);
#endif

#ifndef SW2E_FILE_RUNTIME_C
void func_00117EB0(void);
int func_00117F90(int, int);
void func_00117FA0(void);
void func_001181E0(void);
void func_00118300(int, void *);
void func_001183D0(int, void *);
void func_001185B0(void *, unsigned int);
void func_001185E0(unsigned char *, unsigned int, unsigned char);
void func_00118850(unsigned char *, unsigned int);
void func_00118AC0(unsigned int *, unsigned char *, unsigned int);
#endif

#ifndef SW2E_FILE_SAVE_MISC_C
void func_003DC9E0(int);
void func_003DCA30(void);
int func_003DCF20(unsigned char *, unsigned char, unsigned int);
int func_003DD0C0(unsigned char *, unsigned char *);
int func_003DD1D0(unsigned char *, unsigned int);
unsigned int func_003DD290(unsigned char *, unsigned int);
int func_003DD300(int);
unsigned char *func_003DD3C0(int);
unsigned char *func_003DD440(int);
#ifndef SW2E_OWN_PROTO_func_003DD4F0
unsigned char func_003DD4F0(int);
#endif
unsigned char func_003DD550(int);
int func_003DD5B0(int, int);
void func_003DD810(unsigned char *);
void func_003DD880(void);
unsigned char *func_003DD900(unsigned char *);
void func_003DDA00(void);
void func_003DDB20(void);
void func_003DF970(int, unsigned char *, int, int, unsigned char *);
#endif

#ifndef SW2E_FILE_SC_COND_C
int func_00197670(unsigned char *, short *, int);
unsigned int func_001977B0(unsigned char *, unsigned short);
int func_00197880(int, int, int, int);
unsigned int func_00197AF0(unsigned short *);
unsigned int func_00197B70(unsigned short *);
unsigned char func_00197BD0(unsigned short *);
unsigned int func_00197D90(unsigned short *);
unsigned char func_00197DB0(short *);
unsigned int func_00197E40(unsigned short *);
unsigned int func_00197E70(unsigned short *);
unsigned char func_00197F80(unsigned short *);
unsigned char func_00198170(unsigned short *);
unsigned int func_00198490(unsigned short *);
unsigned char func_001985B0(unsigned short *, int);
unsigned int func_001987A0(unsigned short *);
unsigned char func_00198850(unsigned short *);
unsigned int func_00198970(unsigned short *);
unsigned int func_001989E0(unsigned short *, int);
unsigned int func_00198A60(unsigned short *);
unsigned char func_00198AB0(unsigned short *);
unsigned int func_00198C90(unsigned short *);
unsigned int func_00198D50(unsigned short *);
unsigned int func_00198DD0(unsigned short *);
unsigned char func_00198E60(unsigned short *);
unsigned char func_00198EF0(unsigned short *);
unsigned int func_001990A0(unsigned short *);
unsigned int func_00199120(unsigned short *);
unsigned char func_00199220(unsigned short *);
unsigned char func_00199350(unsigned short *);
unsigned int func_00199450(unsigned short *);
unsigned int func_001994C0(unsigned short *);
unsigned int func_00199560(unsigned short *);
unsigned int func_00199640(unsigned short *);
unsigned int func_001996B0(unsigned short *);
unsigned int func_00199760(unsigned short *);
unsigned int func_00199850(unsigned short *);
unsigned int func_001998C0(unsigned short *);
unsigned int func_001999B0(unsigned short *);
unsigned char func_00199A30(unsigned short *);
unsigned int func_00199AF0(unsigned short *);
unsigned char func_00199B80(unsigned short *);
unsigned char func_00199C30(unsigned short *);
unsigned char func_00199D00(unsigned char *, unsigned int);
unsigned char func_00199DA0(unsigned char *, unsigned int);
unsigned char func_00199EF0(unsigned char *, unsigned int);
void func_0019A060(unsigned char *);
void func_0019A100(unsigned char *);
int func_0019A350(unsigned char *, int);
int func_0019A440(unsigned char *, int);
int func_0019A4F0(unsigned char *, int);
unsigned int func_0019A5A0(unsigned int);
unsigned char *func_0019A6B0(unsigned char *);
unsigned char *func_0019A720(unsigned char *);
void func_0019A790(void);
#endif

#ifndef SW2E_FILE_SC_CTRL_C
void func_00185CA0(void);
void func_00185CE0(void);
void func_00185CF0(void);
void func_00185D10(void);
void func_00185D70(void);
void func_00185DA0(void);
unsigned int func_00185E00(unsigned int, int);
int func_00185EC0(unsigned int);
unsigned int func_00185ED0(unsigned int);
void func_00185F30(unsigned char *, unsigned char *, unsigned char *, int);
int func_00185FB0(unsigned char *, unsigned char *, int);
void func_00186050(void);
void func_00186190(void);
unsigned char *func_00186280(unsigned char *);
unsigned char *func_00186380(unsigned char *);
int func_00186480(int);
void func_001864B0(unsigned char *, float *, int, float);
void func_00186780(unsigned short *);
void func_00186850(unsigned short *);
void func_001869F0(unsigned short *);
void func_00186AD0(unsigned short *);
void func_00186C80(unsigned short *);
void func_00186D50(unsigned short *);
void func_00186E20(unsigned short *);
void func_00186EC0(short *);
#ifndef SW2E_OWN_PROTO_func_00187020
void func_00187020(void);
#endif
void func_00187030(unsigned short *);
void func_00187160(unsigned short *);
void func_001871D0(short *, int);
void func_00187410(unsigned short *);
void func_001874E0(unsigned short *, int);
void func_001875F0(unsigned short *);
void func_001877E0(unsigned char *);
void func_00187920(unsigned short *);
void func_00187A70(unsigned short *, int);
void func_00187F20(unsigned short *);
void func_001882F0(unsigned short *);
void func_00188C00(unsigned short *);
void func_00188C80(unsigned short *);
void func_00188D10(unsigned short *);
void func_00188D50(unsigned short *);
void func_00188DD0(unsigned short *);
void func_00188E90(unsigned short *);
void func_00189080(short *);
void func_00189150(short *);
void func_00189210(unsigned short *);
void func_00189320(unsigned short *);
void func_001893E0(unsigned short *);
void func_001894A0(unsigned short *);
void func_001894E0(unsigned short *);
void func_001895F0(unsigned short *);
void func_00189620(unsigned short *, int);
void func_001896E0(unsigned char *);
void func_00189760(unsigned short *, int);
void func_001898C0(short *, int);
void func_00189A60(short *, int);
void func_00189BD0(unsigned short *);
void func_00189C70(unsigned short *);
void func_00189D00(unsigned short *);
void func_00189D30(unsigned short *);
void func_00189DE0(unsigned short *);
void func_00189E40(unsigned short *);
void func_00189EB0(unsigned short *);
void func_00189F10(unsigned short *);
void func_0018A030(unsigned short *);
void func_0018A130(unsigned short *);
void func_0018A1A0(unsigned short *, int);
void func_0018A220(unsigned short *);
unsigned char *func_0018AC60(unsigned int);
void func_0018ACA0(unsigned char *);
void func_0018AD30(int);
void func_0018ADA0(unsigned char, int);
void func_0018AE70(unsigned char, char *);
void func_0018AEB0(unsigned char, int, int, char *);
void func_0018AF30(void);
unsigned char *func_0018B810(unsigned char *);
unsigned char *func_0018B850(unsigned char *);
void func_0018B890(void);
void func_0018B8A0(void);
void func_0018BA00(unsigned char *, unsigned int, int *, void *);
#ifndef SW2E_OWN_PROTO_func_0018BB20
void func_0018BB20(unsigned int, unsigned int *, unsigned char);
#endif
unsigned char *func_0018BCC0(unsigned char *);
unsigned char *func_0018BD00(unsigned char *);
void func_0018BD40(void);
void func_0018BD50(unsigned char *);
void func_0018BDA0(void);
void func_0018BDE0(void);
unsigned char *func_0018BE30(unsigned char *);
unsigned char *func_0018BEA0(unsigned char *);
void func_0018BF10(void);
void func_0018BF20(void);
unsigned char *func_0018BFA0(unsigned char *);
unsigned char *func_0018C010(unsigned char *);
void func_0018C080(void);
void func_0018C090(void);
int func_0018C0E0(float *);
int func_0018C160(unsigned char *);
int func_0018C2A0(float *);
int func_0018C320(unsigned char *, unsigned char *);
float func_0018C3F0(float *, float *);
int func_0018C420(unsigned char *, unsigned char *);
#endif

#ifndef SW2E_FILE_SC_SYSMSG_C
void func_0022F730(int);
int func_0023C5D0(unsigned char *, unsigned short *);
void func_0023C6A0(unsigned char *, unsigned short *);
void func_0023C770(unsigned char *, unsigned char *, char *);
void func_0023C820(unsigned char *, unsigned char *, char *);
void func_0023C890(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023CA50(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023CC50(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023CD30(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023CE60(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023CF60(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023D190(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023D2B0(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023D500(unsigned char *, unsigned char *, char *, unsigned short *);
int func_0023D6C0(unsigned short);
void func_0023D710(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023D8D0(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023DB80(unsigned char *, unsigned char *, unsigned short *);
void func_0023DBE0(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023DDE0(unsigned char *, unsigned char *, char *, short *);
void func_0023E1D0(unsigned char *, unsigned char *, char *, unsigned short *);
void func_0023E620(unsigned char *, unsigned char *, char *, unsigned short *);
int func_0023E840(unsigned char *);
void func_0023EB40(short *, int, int);
unsigned char *func_0023EC30(unsigned char *);
unsigned char *func_0023ECA0(unsigned char *);
void func_0023ED10(void);
void func_0023ED20(void);
void func_0023ED70(void);
void func_0023ED90(void);
#endif

#ifndef SW2E_FILE_SC_UBASE_C
void func_0019A7B0(void);
int func_0019A800(unsigned char *, int, int, int);
unsigned char *func_0019AD90(unsigned char *);
unsigned char *func_0019AE10(unsigned char *);
unsigned int func_0019AE90(unsigned int);
int func_0019AF10(float, unsigned int, unsigned int);
const char *func_0019AFD0(unsigned int, int);
const char *func_0019B0C0(unsigned int);
char *func_0019B0E0(char *, unsigned int);
char *func_0019B130(char *, unsigned int);
char *func_0019B170(char *, unsigned int, unsigned int);
char *func_0019B200(char *, unsigned int, unsigned int);
char *func_0019B240(char *, unsigned int);
char *func_0019B280(char *, unsigned int);
void func_0019B2E0(char *, unsigned int);
const char *func_0019B340(int);
short func_0019B410(unsigned int, unsigned int);
int func_0019B4E0(int, int);
void func_0019B4F0(int, int);
void func_0019BD90(int);
int func_0019C170(unsigned int, unsigned char, int);
void func_0019CB90(int);
int func_0019CD70(int, unsigned int, int);
void func_0019D1E0(int, int);
void func_0019D360(int, int, short);
void func_0019D410(int);
int func_0019D480(int, int);
void func_0019DD20(void);
void func_0019DD70(void);
void func_0019DDC0(unsigned char *);
void func_0019E1E0(int);
void func_0019E820(void);
void func_0019EBA0(int, unsigned int);
int func_0019EDA0(void);
int func_0019EDC0(void);
int func_0019EDE0(void);
int func_0019EE00(void);
int func_0019EE20(void);
int func_0019EE70(void);
int func_0019EEC0(void);
void func_0019EF10(int);
void func_0019EFD0(void);
void func_0019F350(void);
void func_0019F400(void);
void func_0019F410(void);
void func_0019F550(void);
unsigned char *func_0019F670(unsigned char *);
void func_0019F750(unsigned char *);
unsigned char *func_0019F850(unsigned char *);
void func_0019F920(unsigned char *, const unsigned char *);
void func_0019F940(unsigned char *);
void func_0019F950(unsigned char *);
void func_0019F960(unsigned char *);
void func_0019F970(unsigned char *);
void func_0019F990(unsigned char *);
void func_0019F9B0(unsigned char *, int);
void func_0019FA90(unsigned char *, int);
unsigned int func_0019FB00(void);
int func_0019FB10(void);
int func_0019FB80(void);
int func_0019FB90(void);
unsigned char *func_0019FBA0(int);
unsigned char *func_0019FBC0(int);
unsigned char *func_0019FBE0(void);
unsigned char *func_0019FBF0(void);
unsigned int *func_0019FC20(void);
void func_0019FC30(void);
#ifndef SW2E_OWN_PROTO_func_0019FD50
void func_0019FD50(int, unsigned int *);
#endif
void func_0019FDD0(int);
void func_0019FFE0(void);
void func_001A0020(unsigned int);
void func_001A03A0(unsigned char *, unsigned char);
void func_001A0630(unsigned char *, unsigned char);
void func_001A0650(unsigned char *);
int func_001A0670(void);
int func_001A06D0(void);
int func_001A0700(void);
void func_001A0760(unsigned int, int);
void func_001A09F0(unsigned int, int, unsigned char, int);
int func_001A11F0(unsigned int, int, int, int, unsigned char *);
unsigned char *func_001A1840(int);
unsigned char *func_001A1870(int, int);
unsigned char *func_001A18B0(int, int);
unsigned char *func_001A18E0(int);
unsigned char *func_001A1910(int);
unsigned char *func_001A1950(void);
void func_001A1960(int, unsigned char *, int);
void func_001A1AC0(void);
void func_001A1AE0(unsigned char *);
void func_001A1B20(unsigned char *);
void func_001A1BA0(unsigned char *);
void func_001A1BE0(int);
void func_001A1CD0(void);
void func_001A1D10(void);
void func_001A1E00(unsigned char *, int);
void func_001A1EB0(unsigned char *);
void func_001A1FA0(unsigned char *);
void func_001A2040(void);
int func_001A2070(unsigned int);
int func_001A2120(unsigned int);
int func_001A21D0(unsigned int);
int func_001A2270(unsigned int);
int func_001A2310(unsigned int);
int func_001A23B0(unsigned int);
int func_001A2450(unsigned int);
int func_001A24F0(unsigned int);
void func_001A2590(void);
void func_001A25E0(void);
void func_001A2610(int);
void func_001A26C0(int);
void func_001A2760(void);
void func_001A28F0(void);
void func_001A2940(void);
void func_001A2950(void);
void func_001A2960(void);
#endif

#ifndef SW2E_FILE_SCENE_BATTLE_INITIALIZE_C
void func_001D1E80(void);
void func_001D1F30(void);
void func_001D2250(void);
void func_001D2260(int, unsigned int);
unsigned int func_001D22D0(int);
void func_001D22F0(void);
void func_001D23B0(void);
void func_001D2530(float);
void func_001D28E0(void);
void func_001D2A90(void);
void func_001D2B60(void);
void func_001D2CD0(void);
void func_001D2D10(float);
void func_001D2DF0(float);
int func_001D3040(float);
int func_001D31C0(void);
int func_001D3620(void);
int func_001D3890(float);
void func_001D3BD0(void);
void func_001D3C20(void);
void func_001D3CE0(void);
void func_001D3E50(int, int);
void func_001D4000(void);
void func_001D4150(void);
void func_001D41A0(void);
void func_001D42E0(void);
void func_001D4490(void);
void func_001D47B0(void);
void func_001D47C0(void);
void func_001D4BF0(void *);
void func_001D4C00(unsigned char *);
void func_001D4C20(void *, int);
void func_001D4CA0(void *, int, int, int);
void func_001D4D20(void *, int, int);
void func_001D4D90(float, void *);
void func_001D4DE0(void *, int);
void func_001D4E40(void *, int);
void func_001D4EA0(void *, int);
void func_001D4F00(void *, const unsigned long long *, const unsigned short *);
void func_001D4F60(void *, unsigned int);
void func_001D4FB0(void *);
void func_001D5060(void *);
void func_001D50C0(void *, int);
void func_001D5120(void *, int);
void func_001D51A0(void *, int);
void func_001D51F0(void *, int);
void func_001D5240(void *, int);
void func_001D52A0(void *, unsigned char *);
void func_001D5470(void *, unsigned char *);
void func_001D5730(void *);
void func_001D58C0(void);
void func_001D5AC0(void *);
unsigned char *func_001D5B40(unsigned char *);
void *func_001D5C60(void *);
void func_001D5DA0(void);
void func_001D5DC0(void);
void func_001D5DF0(int);
void func_001D5F00(void);
void func_001D6120(void);
int func_001D6270(float);
void func_001D67D0(void);
void func_001D6840(void);
void func_001D68E0(void);
int func_001D6920(float, int *);
void func_001D6A60(void);
void func_001D6B40(void);
#endif

#ifndef SW2E_FILE_SCENE_BATTLE_MENU_C
void func_0022FF00(void);
int func_0022FF30(void);
int func_0022FF90(void);
int func_00230010(void);
int func_00230050(void);
void func_00230090(void);
void func_002300B0(int);
void func_00230160(void);
void func_00231040(void);
int func_00231180(void);
int func_00231220(int);
void func_002317F0(int);
void func_00231920(void);
int func_00231930(int);
void func_00231DA0(int);
void func_00231ED0(int);
void func_00232150(int);
void func_00232230(unsigned char *);
void func_00232290(unsigned char *);
void func_002322D0(unsigned char **);
void func_00232300(unsigned int);
void func_00232380(unsigned char **);
void func_002324C0(int);
void func_00232540(unsigned char **, int);
void func_00232590(void);
void func_002326E0(void);
void func_00232830(void);
void func_00232B00(void);
int func_00232DD0(unsigned char *);
void func_00232E50(unsigned char **, int, int, int);
void func_00232F20(int);
void func_002334D0(int);
void func_002337D0(int);
void func_00233AF0(int);
void func_00233E00(void);
void func_00233E20(int);
void func_00233E80(int);
void func_00233F80(int);
void func_00234070(void);
void func_00234110(void);
void func_002341E0(int);
void func_00234430(int);
void func_002344F0(int);
void func_002348B0(int);
void func_00234A90(void);
#ifndef SW2E_OWN_PROTO_func_00234B50
unsigned char func_00234B50(int);
#endif
void func_00234B70(int);
void func_00234D70(void);
void func_00234E10(int);
int func_00234ED0(int);
int func_00234EF0(int);
void func_00234F20(void);
void func_00234F60(int);
void func_00235360(int);
void func_00235460(int);
void func_00235560(void);
void func_002355B0(int);
void func_00235870(void);
void func_00235880(void);
void func_002358D0(void);
void func_00235900(void);
void func_00235920(int);
void func_00235990(void);
void func_00235A10(int);
void func_00235A70(void);
void func_00235F70(void);
int func_00235FC0(float);
void func_00236430(void);
void func_00236450(void);
void func_00236C20(void);
#endif

#ifndef SW2E_FILE_SCENE_CONFIG_C
void func_001E3C30(void);
void func_001E3CA0(void);
void func_001E3CD0(void);
void func_001E3D00(void);
void func_001E3D50(void);
void func_001E3D70(void);
void func_001E3D90(void);
void func_001E3DB0(int);
void func_001E4030(void);
void func_001E4080(void);
void func_001E44C0(void);
void func_001E46E0(void);
void func_001E4BF0(void);
void func_001E4E70(void);
void func_001E5060(void);
void func_001E51C0(void);
void func_001E5750(void);
void func_001E5EF0(void);
#ifndef SW2E_OWN_PROTO_func_001E6670
unsigned char func_001E6670(int, int, int);
#endif
void func_001E6860(void);
void func_001E6960(void);
int func_001E69B0(float);
void func_001E6BB0(void);
void func_001E6BC0(void);
#endif

#ifndef SW2E_FILE_SCENE_CONQUEST_C
void func_002F1950(void);
void func_002F19B0(void);
void func_002F19E0(void);
void func_002F1A20(void);
void func_002F1A50(void);
int func_002F1BA0(void);
void func_002F1C10(void);
void func_002F1E00(void);
void func_002F1E10(void);
int func_002F1EE0(void);
void func_002F2520(void);
int func_002F2580(void);
void func_002F2620(void);
#ifndef SW2E_OWN_PROTO_func_002F26D0
unsigned short func_002F26D0(int);
#endif
void func_002F26F0(void);
#endif

#ifndef SW2E_FILE_SCENE_DEMO_C
void func_001BEAB0(void);
void func_001BEAE0(void);
void func_001BEB30(void);
void func_001BEB60(void);
int func_001BEBB0(void);
unsigned int func_001BEBC0(const unsigned int *, int, const unsigned int *, int, int);
int func_001BECA0(int);
int func_001BEDB0(int);
int func_001BEEA0(int);
int func_001BEF80(int);
int func_001BF080(int);
int func_001BF180(int);
int func_001BF230(int, int);
unsigned int func_001BF2C0(int, int);
void func_001BF340(void);
unsigned int func_001BF4C0(void);
int func_001BF590(unsigned int);
void func_001BF5E0(int);
void func_001BFDB0(int);
int func_001BFF50(void);
void func_001BFFA0(void);
void func_001BFFB0(void);
int func_001BFFE0(void);
void func_001C0230(void);
void func_001C0240(void);
#endif

#ifndef SW2E_FILE_SCENE_EDIT_C
unsigned char *func_003766C0(void);
unsigned char *func_003766D0(void);
unsigned char *func_003766E0(void);
unsigned char *func_003766F0(void);
void func_003767A0(int);
void func_003767E0(void);
unsigned char *func_00376810(void);
int func_003768B0(unsigned char *, unsigned char *, int);
int func_00376B20(char *, unsigned char *);
void func_00376D20(const char *, unsigned char *);
void func_00376DA0(unsigned char *);
void func_00376DE0(unsigned char *, unsigned char);
void func_00376E00(unsigned char *, int, int);
void func_00376EC0(unsigned char);
void func_00376EE0(int);
void func_00377170(unsigned char);
void func_00377190(int);
void func_00377210(unsigned char);
void func_00377230(int);
void func_00377250(unsigned char);
void func_00377270(unsigned char);
void func_00377290(unsigned char);
void func_003772D0(unsigned char);
void func_003772F0(unsigned char);
void func_00377310(unsigned char);
int func_00377330(int);
int func_00377380(int);
void func_003774E0(int);
void func_003776D0(void);
int func_00377730(int);
int func_00377780(int *, int, int);
int func_00377800(int *, int, int);
int func_00377880(int *, int *, int, int, int);
int func_00377930(int *, int *, int, int, int);
void func_003779E0(int);
void func_00377AA0(void);
void func_00377BC0(int);
void func_00377D10(int);
int func_00377D50(void);
int func_00377D80(void);
int func_00377DF0(void);
int func_00377E20(void);
int func_00377E70(int);
int func_00377FE0(int, int *, int, const unsigned char *, int);
int func_003780A0(int, int *, int, const unsigned char *, int);
int func_00378150(int *, int *, int, const unsigned char *, int);
int func_00378210(int *, int *, int, const unsigned char *, int);
int func_003782D0(int *, int *, int, int);
int func_003783D0(int *, int *, int, int);
int func_00378460(int *, int *, int, int);
int func_00378520(int *, int *, int, int);
int func_003785C0(int);
int func_003786B0(int);
int func_003787F0(int);
int func_003788B0(int);
int func_00378960(void);
int func_003789B0(void);
int func_00378F70(void);
int func_00379280(void);
int func_00379620(void);
int func_003798A0(void);
int func_00379C50(void);
int func_0037A020(void);
int func_0037A1C0(void);
int func_0037A360(void);
int func_0037A610(void);
int func_0037AB50(void);
int func_0037B280(void);
void func_0037BB60(void);
void func_0037BC70(int, int);
void func_0037BE30(int, int, int, int);
void func_0037BED0(void);
void func_0037BF00(void);
void func_0037C020(void);
void func_0037C0B0(void);
void func_0037C130(void);
void func_0037C1A0(void);
void func_0037C280(void);
void func_0037C480(void);
void func_0037C5A0(void);
void func_0037C750(void);
void func_0037C9E0(void);
void func_0037CA30(void);
void func_0037CA80(void);
unsigned char func_0037CAE0(const unsigned char *);
void func_0037CB00(void);
void func_0037CC10(void);
void func_0037CCA0(void);
void func_0037CF40(void);
void func_0037D060(void);
void func_0037D150(void);
void func_0037D240(void);
void func_0037D250(void);
void func_0037D2C0(void);
int func_0037D350(float);
void func_0037D9E0(void);
void func_0037DA10(void);
#endif

#ifndef SW2E_FILE_SCENE_EMPTY_C
void func_00236C50(void);
void func_00236D00(void);
int func_00236D10(void);
void func_00236D20(void);
void func_00236D30(void);
void func_00236D40(void);
void func_00236D50(void);
int func_00236D60(void);
void func_00236D70(void);
void func_00236D80(void);
#endif

#ifndef SW2E_FILE_SCENE_INITIALIZE_C
void func_0015FE60(void);
void func_0015FE70(void);
int func_0015FE80(void);
void func_0015FF70(void);
void func_0015FFF0(void);
void func_00160010(int);
void func_00160020(int);
int func_00160030(unsigned char);
void func_00160220(void);
void func_001603D0(void);
void func_00160510(void);
void func_001605B0(void);
int func_001605D0(void);
void func_00160F70(void);
void func_00160F80(void);
void func_00160FA0(void);
int func_00161030(void);
void func_00161170(void);
void func_00161250(void);
void func_00161270(void);
int func_001612A0(void);
void func_00161420(void);
void func_00161430(void);
#endif

#ifndef SW2E_FILE_SCENE_LOADING_C
unsigned int func_002F0810(unsigned int);
void func_002F0850(float, float, float, float *, float *);
int func_002F08F0(unsigned char *, void *, int);
void func_002F1110(void *);
void func_002F1360(void *);
void func_002F13C0(void *);
void func_002F1500(void *);
void func_002F1550(void *);
void func_002F15A0(void *);
void func_002F15E0(unsigned int, int);
void func_002F1660(void);
void func_002F16B0(void);
void func_002F16D0(void);
void func_002F1790(void);
void func_002F17D0(void);
int func_002F1800(void);
void func_002F1920(void);
void func_002F1930(void);
#endif

#ifndef SW2E_FILE_SCENE_POST_BATTLE_C
void func_0021A720(unsigned char *, unsigned int);
unsigned char func_0021A7C0(unsigned int);
void func_0021A840(int);
int func_0021AB90(int);
void func_0021AC60(int, void *);
void func_0021AD10(int);
void func_0021B270(int);
int func_0021B380(void);
int func_0021B530(void);
int func_0021B640(void);
void func_0021B660(int);
void func_0021BA40(void);
void func_0021BC80(void);
int func_0021BE80(void);
void func_0021BFC0(int);
void func_0021C090(void);
void func_0021C0D0(void);
void func_0021C1D0(void);
void func_0021C1F0(void);
void func_0021C280(void);
void func_0021C390(void);
void func_0021C5F0(void);
void func_0021D050(void);
int func_0021D0D0(int, int);
void func_0021E1F0(int);
int func_0021E430(unsigned int);
int func_0021E520(int);
int func_0021ED70(int, int);
int func_0021EF50(int);
int func_0021F680(void);
void func_00220140(void);
void func_00220150(void);
void func_002205E0(int);
unsigned char *func_00220680(int);
void func_002206B0(int);
void func_002206F0(int);
#endif

#ifndef SW2E_FILE_SCENE_PRE_BATTLE_C
int func_00220780(void);
int func_002207F0(void);
int func_002208C0(void);
int func_002208D0(unsigned int);
void func_00220970(int);
void func_002209E0(void);
void func_00221710(int);
void func_00221890(void);
int func_00221950(int);
int func_00221AB0(int);
int func_00221F40(int);
void func_00221F70(int);
void func_00222450(int);
void func_00222530(unsigned char *);
void func_00222590(unsigned char *);
void func_002225D0(unsigned int);
void func_00222650(int);
void func_002226D0(unsigned char **);
int func_002228A0(unsigned char *);
void func_00222910(int);
void func_00222D90(int);
void func_00223090(int);
void func_00223100(void);
void func_00223120(int);
void func_00223220(int);
void func_00223600(int);
void func_00223B60(unsigned char *);
void func_00223BB0(int);
void func_00224060(int);
void func_00224080(int);
void func_002240A0(void);
void func_00224290(int *);
void func_00224390(void);
void func_00224480(int);
void func_00224650(int *, int *, int, int);
void func_00224770(int *, int *, int, int);
void func_00224870(int);
void func_00224B00(int);
void func_00224D70(int);
void func_00224DD0(void);
void func_00224DF0(void);
void func_00224E20(int);
void func_00224FD0(int);
void func_00224FF0(void);
void func_00225100(void);
void func_00225130(void);
void func_00225170(int);
void func_00225370(int);
void func_002254B0(int);
void func_002254F0(void);
void func_00225560(int, int);
void func_002256A0(int);
void func_002258E0(void);
void func_00225950(int);
void func_00225B10(void);
void func_00225ED0(void);
void func_00225F20(void);
void func_00225FB0(void);
void func_00226080(void);
void func_002260F0(void);
void func_00226100(void);
void func_002261B0(void);
void func_00226240(void);
void func_00226380(void);
void func_00226570(void);
void func_002267F0(void);
void func_00226BE0(void);
void func_00226C10(void);
void func_00226D00(void);
int func_00226D90(float);
int func_00227060(float);
int func_002273B0(float);
void func_00227530(void);
void func_00227560(void);
void func_002275C0(void);
void func_002280C0(void);
void func_00228150(void);
#endif

#ifndef SW2E_FILE_SCENE_SEASON_ANIME_C
void func_003DAB30(void);
void func_003DAB60(void);
int func_003DAB70(void);
void func_003DAB90(void);
void func_003DABC0(void);
#endif

#ifndef SW2E_FILE_SCENE_SETUP_EMP_MOGI_C
void *func_00390940(void);
void func_00390950(void);
void func_003909A0(void);
void func_00390C70(void);
void func_00390E30(void);
int func_00390EE0(void);
void func_003911A0(void);
void func_003911B0(void);
#endif

#ifndef SW2E_FILE_SCENE_SHOP_C
int func_0029FB70(void);
void func_0029FBA0(int);
int func_0029FC40(int);
int func_0029FD20(void);
int func_0029FD50(int);
unsigned int func_0029FD70(void);
void *func_0029FD90(int);
void func_0029FDB0(int);
void func_0029FE50(void);
void func_002A01D0(int);
void func_002A0920(int);
void func_002A0B40(int);
void func_002A1380(void);
void func_002A1650(void);
void func_002A1760(void);
void func_002A18D0(int);
void func_002A1E90(int);
void func_002A2110(int);
void func_002A21B0(int, int);
int func_002A2640(void);
void func_002A2770(void);
void func_002A29E0(void);
int func_002A2B00(int, int, int, int);
int func_002A2B90(int);
void func_002A2BE0(void);
int func_002A2EF0(int);
void func_002A3300(int);
void func_002A3580(int);
void func_002A3920(int);
int func_002A3DB0(int);
void func_002A41D0(void);
void func_002A4210(void);
void func_002A4550(void);
void func_002A45E0(void);
int func_002A4600(float);
void func_002A4940(void);
void func_002A4950(void);
void func_002A5000(int);
#endif

#ifndef SW2E_FILE_SCENE_START_UP_C
void *func_00365440(void);
int *func_00365450(void);
void *func_00365460(void);
void *func_00365470(void);
void *func_00365480(void);
void *func_00365490(void);
int func_003654A0(int);
int func_003654F0(int);
void func_00365530(void);
void func_003655F0(void);
void func_00365650(void);
void func_00365690(void);
void func_003659A0(void);
void func_00365A40(int);
void func_00365A80(int, int, int, int);
void func_00365B60(int, int);
void func_00365D50(void);
void func_00366030(void);
int func_00366120(int);
void func_00366160(int, int);
void func_003661B0(void);
void func_00366300(void);
void func_00366380(void);
void func_00366520(void);
void func_003665B0(void);
void func_00366600(void);
void func_00366650(void);
void func_00366670(void);
void func_003666B0(void);
void func_00366740(void);
void func_00366AC0(void);
void func_00366B10(void);
void func_00366D70(void);
int func_003671F0(void);
void func_00367270(void);
void func_003672D0(void);
void func_00367330(void);
void func_003673B0(void);
void func_003673E0(void);
void *func_00367C20(int);
void func_00367CF0(void);
void func_00368980(void);
void func_00368AD0(void);
void func_00368B50(void);
void func_00368C00(void);
void func_00368CB0(void);
int func_00368E60(void);
void func_00368EC0(void);
void func_00369220(void);
int func_00369230(void);
void func_00369450(void);
void func_003694B0(void);
#endif

#ifndef SW2E_FILE_SCENE_TREASURES_C
void func_001E7110(int);
void func_001E7290(void);
int func_001E7680(void *);
void func_001E7830(void);
void func_001E7D00(float);
void func_001E7D60(float);
void func_001E7DC0(void);
void func_001E8010(void);
void func_001E8050(void);
void func_001E80B0(float);
void func_001E8110(void);
void func_001E8200(void);
void func_001E8600(void);
void func_001E86A0(void);
void func_001E86D0(void);
void func_001E8A20(void);
void func_001E8A50(void);
void func_001E8A80(void);
void func_001E8AB0(void *);
void func_001E8B30(void);
void func_001E8DD0(void);
int func_001E8EB0(float);
void func_001E9140(void);
void func_001E9150(void);
#endif

#ifndef SW2E_FILE_SCENE_TUTORIAL_C
void func_003F2A50(void);
void func_003F2A70(void);
int func_003F2A90(void);
void func_003F2B00(void);
void func_003F2B10(void);
void func_003F2B20(void);
int func_003F2BE0(void);
void func_003F2C40(void);
void func_003F2DE0(void);
void func_003F2F60(void);
void func_003F3440(void);
void func_003F3470(int);
int func_003F3690(int);
void func_003F3790(void);
void func_003F3840(void);
void func_003F3970(int);
void func_003F39C0(int);
void func_003F3A50(int, int, int, int);
void func_003F3B40(void);
void func_003F3E90(void);
void func_003F3FF0(void);
void func_003F4150(void);
void func_003F4240(int);
void func_003F4380(void);
void func_003F4530(void);
void func_003F4540(void);
int func_003F4550(void);
void func_003F4620(void);
void func_003F46B0(void);
int func_003F48B0(int);
void func_003F4900(int, unsigned char);
void func_003F49C0(void);
void func_003F4A00(int);
int func_003F4CB0(void);
void func_003F4D20(int);
int func_003F4D40(int);
int func_003F4D60(int);
int func_003F4E70(void);
int func_003F4EA0(unsigned int);
void func_003F4ED0(void);
void func_003F4F00(void);
void func_003F4F40(void);
int func_003F5120(int);
int func_003F5410(void);
void func_003F5430(void);
void func_003F54C0(void);
#endif

#ifndef SW2E_FILE_SCORE_COUNTER_C
void func_002649C0(int);
#endif

#ifndef SW2E_FILE_SHOP_WINDOWS_C
void func_002A6A00(unsigned char, int);
unsigned int *func_002A81C0(float, unsigned int *, unsigned char *, unsigned int);
unsigned int *func_002A83C0(float, unsigned int *, unsigned char *, unsigned int);
void func_002A85F0(int, int, int, int, int, int);
void func_002AA8D0(unsigned char *, int, int *, int, int, int, int, int, int);
void func_002AB0E0(unsigned int, unsigned int, unsigned int, int, int, int, int, unsigned char *, int, int);
void func_002ABB40(int, int, int, int, int, int);
void func_002AC7F0(unsigned int, unsigned int, unsigned int, void *, unsigned char, unsigned char);
void func_002ACC30(unsigned int, unsigned int, unsigned int, unsigned char, void *, int);
void func_002ACEC0(unsigned int, unsigned int, unsigned int, unsigned char, void *, int);
void func_002AD0B0(unsigned int, int, unsigned int, void *, unsigned char, unsigned char, unsigned char);
unsigned int *func_002AE2A0(float, unsigned int *, unsigned char *, float *);
#endif

#ifndef SW2E_FILE_SKILL_LINES_C
void func_002CE1B0(int, int, int, int, unsigned char, int, unsigned int, unsigned char, int, int, int);
void func_003DC300(void);
#endif

#ifndef SW2E_FILE_SKY_WEATHER_C
void func_002E4AD0(int, float *);
void func_002E4C40(void);
void func_002E6280(unsigned char *);
void func_002E6410(float, float *, int);
void func_002E6A70(float, float *, unsigned char *, int);
void func_002E6E40(int);
void func_002E7570(float);
void func_002E7DA0(int);
#endif

#ifndef SW2E_FILE_SMALL_ACCESS_C
void func_00100230(void);
unsigned int func_0017E0B0(void);
void func_001EA220(int);
void func_001EE3A0(unsigned char *);
void func_00229E20(int);
void func_00256300(int *);
void func_002D6FA0(unsigned char *, unsigned char *, int);
void func_002D6FB0(void);
void func_002DAE50(void);
void func_002DB570(int);
void func_002DB990(int);
void func_002E52E0(int);
int func_002ED160(void);
unsigned int func_00389090(void);
unsigned int func_003890A0(void);
int func_0038C7C0(void);
void func_0038D330(void);
int func_0038F4A0(void);
int func_003F11C0(void);
#endif

#ifndef SW2E_FILE_SMALL_MISSING_C
void func_0017E060(int);
void func_00211BF0(int, int);
unsigned char *func_0021A630(void);
int func_0022CD70(unsigned char *, unsigned char *);
void func_0022F450(char *, unsigned int);
void func_0022F4B0(char *, unsigned int);
void func_002454E0(unsigned char *, unsigned char *);
void func_00245510(unsigned char *, unsigned char *);
void func_002872B0(void);
int func_00291F10(unsigned char *, float *);
unsigned int func_0029D200(unsigned char *, unsigned int);
int func_002A85C0(int);
void func_002BFD30(unsigned char *);
int func_002C1080(unsigned char *, unsigned char);
int func_002D6F80(unsigned short, unsigned short);
int func_002D6F90(unsigned short, unsigned char *, unsigned char *, int, unsigned int);
void func_00380E80(int, int, int, int);
void func_003AEF30(int);
void func_003B4F50(unsigned int, int, int, int, int, int);
void func_003EF930(int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_SOUND_CMD_C
void func_001171A0(void);
void func_001171B0(void);
void func_00117220(int);
#ifndef SW2E_OWN_PROTO_func_00117280
void func_00117280(int, int, unsigned int, int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_00117360
void func_00117360(int, int, unsigned int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_00117410
void func_00117410(int, int, unsigned int, int, int, int, int);
#endif
unsigned short func_001174F0(int, int, unsigned short);
void func_00117620(int);
void func_00117650(unsigned int, unsigned int);
void func_00117780(int, int);
void func_001178A0(void);
void func_001178E0(int, int);
void func_00117A40(unsigned int, int);
void func_00117A90(unsigned int, int);
void func_00117AE0(int, int);
int func_00117B20(int, unsigned int *);
unsigned int func_00117B90(void);
void func_00117BA0(unsigned int);
void func_00117BD0(void);
#ifndef SW2E_OWN_PROTO_func_00117C70
unsigned int func_00117C70(unsigned short);
#endif
unsigned short func_00117C80(void);
#ifndef SW2E_OWN_PROTO_func_00117C90
unsigned char func_00117C90(int);
#endif
void func_00117CC0(void);
void func_00117CE0(int);
void func_00117D00(unsigned int *, int, int, int, int, int);
unsigned int func_00117DE0(void);
void func_00117DF0(unsigned int);
void func_00117E30(void);
#endif

#ifndef SW2E_FILE_SOUND_FRONT_C
int func_0023A160(void);
void func_0023A170(int);
void func_0023A180(int, int, int);
int func_0023A260(void);
void func_0023A290(int);
int func_0023A2F0(int, int, int);
void func_0023A3D0(void);
int func_0023A410(void);
int func_0023A480(int);
int func_0023A4F0(int);
int func_0023A560(int);
int func_0023A5C0(int);
int func_0023A630(void);
int func_0023A660(int);
int func_0023A6D0(int);
int func_0023A760(int);
int func_0023A7D0(int);
int func_0023A830(void);
void func_0023A860(void);
int func_0023A8B0(int);
int func_0023A900(int, int);
void func_0023A960(int);
int func_0023A9B0(int, int);
void func_0023AA10(int);
void func_0023AA40(void);
void func_0023AA60(int, unsigned int, int);
void func_0023AB00(int, int);
void func_0023AB20(void);
void func_0023AB70(unsigned int);
void func_0023ABC0(void);
void func_0023AC40(void);
void func_0023AC70(unsigned int, int, int, int, int);
void func_0023ACC0(unsigned int, int);
void func_0023AD10(unsigned int, int, int, int, int);
void func_0023AD60(int);
void func_0023ADA0(void);
void func_0023AE30(int, int);
void func_0023AF50(int, int);
void func_0023B320(void);
void func_0023B3C0(int, int);
void func_0023B530(unsigned int);
void func_0023B580(void);
void func_0023B5C0(void);
void func_0023B5F0(void);
int func_0023B650(void);
void func_0023B8A0(void);
void func_0023BA20(void);
void func_0023BBE0(void);
int func_0023BBF0(int);
int func_0023BC20(int);
void func_0023BC50(void);
void func_0023BF10(void);
void func_0023BF50(void);
void func_0023BFA0(void);
void func_0023BFF0(void);
void func_0023C050(int);
void func_0023C0D0(void);
void func_0023C100(void);
void func_0023C120(void);
void func_0023C150(void);
void func_0023C160(void);
#endif

#ifndef SW2E_FILE_SOUND_POINTS_C
void func_001142A0(unsigned char *);
void func_00114470(unsigned char *, float, float, float, float);
void func_00114490(unsigned char *, unsigned char *);
void func_002A5880(void);
int func_002A59F0(int, int);
void func_002A5A60(unsigned int, float, float, float, float, float);
void func_002A5B10(unsigned int);
void func_002A5FD0(unsigned int, unsigned int);
void func_002A60C0(void);
void func_002A6290(void);
void func_002A62B0(int, unsigned int);
unsigned int func_002A6910(unsigned int, int, unsigned char *);
void func_002A6D20(unsigned int, int);
void func_002A6D50(unsigned char *, unsigned char *);
int func_002A71A0(unsigned char *, unsigned char *, int);
void func_002A7560(void);
#endif

#ifndef SW2E_FILE_SOUND_STREAM_C
void func_001148D0(float *, unsigned char *);
void func_00114B20(void);
void func_00114B70(unsigned short);
unsigned short func_00114BB0(void *);
unsigned short func_00114C10(int, unsigned short);
void func_00114C70(int);
void func_00114C90(int);
unsigned char func_00114D30(int);
unsigned char func_00114DB0(void);
void func_00114DC0(void);
void func_00114DF0(int);
void func_00114E30(void);
int func_00114FA0(int, int);
int func_001151C0(void);
void func_00115270(void);
void func_001152A0(void);
void func_00115320(int, int, int);
void func_001153B0(void);
#ifndef SW2E_OWN_PROTO_func_001153F0
void func_001153F0(unsigned short);
#endif
#ifndef SW2E_OWN_PROTO_func_00115430
unsigned short func_00115430(void);
#endif
#ifndef SW2E_OWN_PROTO_func_00115450
void func_00115450(int, unsigned short);
#endif
void func_001154A0(int);
unsigned int func_001154C0(int);
void func_00115550(void);
void func_001155A0(int);
void func_001155F0(int);
void func_00115810(unsigned short);
int func_00115820(void);
void func_00115860(int);
#endif

#ifndef SW2E_FILE_SPRITE_MISC_C
void func_00285E50(unsigned int, unsigned int, unsigned int, int, int);
void func_00396160(unsigned int);
void func_003D4D20(unsigned char *, int, int, int, int, int, int, int, int, int, int, unsigned char, int, int, int);
#endif

#ifndef SW2E_FILE_STAGE_C
void func_001930D0(unsigned int, float *);
unsigned int func_001934D0(void);
float func_001934E0(int);
int func_00193500(float);
int func_00193570(float *);
int func_00193620(float *);
void func_00193710(unsigned int, float *);
void func_00193830(unsigned int);
void func_001938B0(unsigned int, float *);
void func_00193940(void);
void func_00193980(float);
unsigned char *func_00193A50(unsigned char *);
void func_00193A70(void);
void func_00193AA0(void);
void func_00193B90(void);
void func_00193D40(unsigned int);
void func_00193EA0(void);
void func_00193FB0(void);
void func_00193FF0(void);
void func_00194010(void);
void func_00194100(void);
void func_00194130(void);
int func_001941C0(int);
int func_00194260(int, int);
unsigned int func_00194290(void);
unsigned int func_001942A0(void);
unsigned int func_001942B0(void);
unsigned int func_001942C0(void);
int func_001942E0(int, int);
void func_00194330(unsigned char *, int, int);
void func_001943B0(float *);
void func_001943F0(unsigned char **, int, int);
unsigned char *func_00194450(int, int);
unsigned char *func_00194480(int, int, int);
unsigned int func_00194530(void);
unsigned int func_00194560(void);
unsigned int func_00194570(void);
unsigned int func_00194580(void);
unsigned int func_00194590(int, int);
unsigned int func_001945B0(int, int, int);
unsigned int func_001945E0(int, int, int);
unsigned int func_001946A0(float *, unsigned char);
unsigned char func_001947C0(int, int, unsigned int, unsigned char, int);
unsigned char func_00194840(int, int, int, unsigned int, unsigned char);
unsigned int func_001948A0(int, int, int);
unsigned int func_00194950(int, int);
unsigned char func_00194990(int, int);
void func_001949C0(void);
void func_00194D10(float, unsigned char *, unsigned char *, unsigned int *);
void func_00195090(float, float, unsigned char *, unsigned char *, unsigned int *);
void func_00195390(float, float, unsigned char *, unsigned char *, unsigned int *);
void func_001956A0(unsigned char *, unsigned int *);
void func_00195920(unsigned int, float *);
void func_00195C20(void);
void func_00195C60(void);
void func_00195CE0(void);
void func_00195D20(void);
void func_00195DB0(void);
void func_00195DC0(unsigned char *, unsigned int);
int func_00195E30(int, int);
void func_00195EF0(void);
void func_00196530(void);
unsigned int func_00196540(unsigned char *);
void func_001966C0(unsigned char *, unsigned char *, unsigned int);
void func_001967E0(float *, float *);
void func_00196850(float *, float *, float *);
unsigned char *func_00196920(int);
void func_00196980(void);
unsigned int func_00196A10(void);
unsigned int func_00196A20(void);
unsigned int func_00196A40(void);
unsigned int func_00196A50(void);
unsigned int func_00196AA0(void);
unsigned int func_00196AB0(void);
unsigned int func_00196B00(void);
void func_00196B10(int);
unsigned char *func_00196C50(void);
unsigned char *func_00196C80(void);
void func_00196CB0(float, unsigned int);
float func_00196D40(int);
int func_00196D70(unsigned int);
int func_00196DC0(unsigned int);
void func_00196E10(unsigned int);
void func_00196E80(void);
void func_00196EA0(void);
void func_00197010(unsigned char *);
unsigned char *func_00197050(int);
void func_00197080(unsigned char *);
void func_001970C0(void);
unsigned char *func_00197130(unsigned char *);
unsigned char *func_00197230(unsigned char *);
void func_001972F0(void);
void func_00197300(unsigned int *);
void func_00197420(void);
void func_00197470(unsigned char *);
float func_00200110(unsigned int, float *);
void func_00200130(float *);
void func_002003D0(void);
unsigned int func_00200490(int, unsigned int);
unsigned int func_002007A0(int, unsigned int);
void func_00200AB0(void);
void func_00200CE0(int);
void func_00200EF0(void);
void func_00201030(void);
void func_002011B0(void);
void func_002013E0(void);
void func_00201470(void);
#endif

#ifndef SW2E_FILE_STAGE_FX_DIGITS_C
void func_002C1A60(int, int *);
void func_002C1CC0(unsigned char *);
void func_002C1DC0(void);
int func_002C1EF0(unsigned char *);
int func_002C25B0(unsigned char *);
int func_002C27B0(unsigned char *, int);
int func_002C2FC0(unsigned char *);
int func_002C46B0(unsigned char *);
void func_002C5C60(int, int, int, int, int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_002C98E0
void func_002C98E0(int, int, int, int, int, int, int, int, int);
#endif
float func_002CA730(unsigned int, int);
int func_002CAA90(unsigned int, int);
void func_002CB550(int, int, int, int, int, int, int, int, int, int, int, unsigned char, int);
void func_002CD5E0(int, int, int, int, int, int, int, int, int);
void func_002CD940(float, int, int, int, int, int);
void func_002CDB70(float, int, int, int, int, int);
void func_002CEF60(int, int, int, int, int, int, int, unsigned char, int, int, int, int);
void func_002CF670(int, int, int, int, int, int, int, int, int);
#endif

#ifndef SW2E_FILE_STAGE_NODES_C
void func_001F5570(unsigned char *, int);
float func_001F5900(unsigned char *);
unsigned int func_001F5A60(unsigned char *, unsigned char *, float *, int);
int func_001F62C0(unsigned char *);
int func_001F67B0(unsigned char *);
void func_001F6970(unsigned char *, unsigned char *, int);
#ifndef SW2E_OWN_PROTO_func_001F6CA0
void func_001F6CA0(float, unsigned short, float *, unsigned int);
#endif
void func_001FEEC0(unsigned char *, int, unsigned int);
void func_001FF0C0(void);
void func_001FF0D0(void);
unsigned int func_001FF100(unsigned int, int);
unsigned int func_001FF120(unsigned int);
unsigned char *func_001FF140(unsigned int);
unsigned char *func_001FF230(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_001FF450
void func_001FF450(float, unsigned char *);
#endif
void func_001FFF00(void);
void func_001FFF10(unsigned int, unsigned int);
float func_0020A060(unsigned char *, float *);
void func_0022FF10(void);
#endif

#ifndef SW2E_FILE_STAGE_OBJ_MOVES_C
unsigned int func_002BC110(unsigned char *, unsigned int);
void func_002BD860(float, unsigned char *);
int func_002BE4F0(unsigned char *);
int func_002BE620(unsigned char *, unsigned int);
void func_002BE980(float, unsigned char *);
void func_002BF050(float, unsigned char *);
int func_002BF230(unsigned char *);
int func_002BF3E0(unsigned char *, unsigned int);
float func_002BF520(unsigned char *, float *, float *);
int func_002C0010(unsigned char *);
int func_002C0400(unsigned char *);
void func_002C0750(unsigned char *);
void func_002C0980(unsigned char *, float *, float *);
void func_002C0C80(unsigned char *);
int func_002C0EE0(unsigned char *);
#endif

#ifndef SW2E_FILE_STAGE_OBJS2_C
int func_002B8790(unsigned char *);
float func_002BA6E0(unsigned char *);
unsigned char *func_002BA740(unsigned char *);
unsigned int *func_002BBC60(int, int, unsigned int *, int);
unsigned int func_002BBEB0(void);
int func_002BBF60(float *, float *);
int func_002BC2B0(unsigned char *, int *);
void func_002BC660(void *, const void *, int);
int func_002BC680(unsigned char *, int *);
int func_002BC770(unsigned char *, unsigned int, unsigned int, unsigned char);
void func_002BC9B0(unsigned char *);
int func_002BC9F0(short *, int *);
void func_002BCA70(void);
void func_002BCAE0(unsigned char *, unsigned char *, unsigned int);
int func_002BDC40(int *);
int func_002BDD10(int *);
int func_002BDE30(unsigned char *, int);
void func_002BE2C0(unsigned char *, float *);
void func_002BE350(unsigned char *);
int func_002BE3A0(int, int, char);
int func_002BE420(int, int, char);
void func_002BEAE0(int *, unsigned int);
int func_002BEE30(int, unsigned char *, unsigned char);
#ifndef SW2E_OWN_PROTO_func_002BFAB0
void func_002BFAB0(float, unsigned char *);
#endif
int func_002BFCB0(int, unsigned char *, int);
int func_002BFCC0(int, unsigned char *, unsigned char);
int func_002C1260(unsigned char *, unsigned int, unsigned int);
int func_002C12C0(unsigned short *, void *);
int func_002C1540(unsigned char *, int);
int func_002C1600(int, unsigned char *);
int func_002C1830(unsigned char *, unsigned int, unsigned int);
int func_002C1880(unsigned short *, void *);
void func_002C2100(int, unsigned char *, int);
int func_002C2110(int, unsigned char *);
void func_002C2120(int, unsigned char *, unsigned char);
int func_002C2240(int, int, char);
int func_002C25A0(int, unsigned char *, int);
void func_002C2D80(int *, unsigned int);
int func_002C3500(unsigned char *);
int func_002C3560(unsigned char *, unsigned int);
int func_002C3650(unsigned char *, unsigned int, unsigned int);
void func_002C37E0(int, int, int);
int func_002C3980(int, unsigned char *, char);
int func_002C3B60(int, unsigned char *);
void func_002C3C00(int, unsigned char *, char);
int func_002C3E20(char *, unsigned int, unsigned int);
int func_002C3EF0(int, unsigned char *, int);
int func_002C3F90(int, unsigned char *, int);
void func_002C4250(int, unsigned char *, unsigned char);
int func_002C43C0(unsigned char *, unsigned int, unsigned int);
int func_002C49D0(unsigned char *, char);
#endif

#ifndef SW2E_FILE_STAGE_SCRIPT_C
void func_002C03C0(int);
void func_002C1220(const unsigned char *, unsigned int);
void func_002C1450(int, int);
int func_002C1480(unsigned char *, int *);
int func_002C14D0(int, unsigned char *, unsigned char);
void func_002C17E0(void);
void func_002C1800(const unsigned char *, int);
void func_002C19E0(int, unsigned char *);
void func_002C1A00(unsigned char *);
int func_002C1A30(unsigned char *, int);
void func_002C1B90(int, unsigned char *, unsigned int);
unsigned char func_002C1BB0(int, unsigned char *);
void func_002C1BE0(int, unsigned char *, unsigned char);
void func_002C1C10(unsigned char **);
void func_002C1C80(void);
void func_002C1C90(const unsigned char *);
int func_002C1E80(void);
int func_002C2080(unsigned char *, unsigned char);
void func_002C2130(unsigned char *);
int func_002C2190(unsigned int);
int func_002C21C0(unsigned int, int, unsigned char);
int func_002C22F0(unsigned char *);
void func_002C2570(const unsigned char *);
void func_002C2A10(void);
void func_002C2A30(unsigned char *, int);
void func_002C2A90(int, unsigned char *);
void func_002C2AB0(unsigned char *);
int func_002C2AE0(unsigned char *, int);
void func_002C3320(float, unsigned char *);
void func_002C3390(const unsigned char *);
unsigned char func_002C3540(int);
void func_002C3620(const unsigned char *);
void func_002C3D60(void);
unsigned char *func_002C3D90(unsigned char);
void func_002C3E00(unsigned char *);
void func_002C42C0(const unsigned char *, unsigned int);
int func_002C4300(int, unsigned char *, char);
void func_002C4380(const unsigned char *, unsigned int);
unsigned char *func_002C44E0(void);
#endif

#ifndef SW2E_FILE_STAGE_SCRIPT2_C
void func_002B9D70(int);
float func_002B9DC0(float, float);
void func_002BAF70(float, unsigned char *);
int func_002BBD00(unsigned char *, unsigned int, unsigned int);
void func_002BBD90(int);
void func_002BBE70(void);
void func_002BBF00(unsigned int);
unsigned char *func_002BBF40(unsigned int);
int func_002BCBF0(unsigned char *, unsigned char *);
void func_002BD730(unsigned char *, unsigned char *, unsigned int);
#ifndef SW2E_OWN_PROTO_func_002BD750
unsigned char func_002BD750(unsigned char *, unsigned char *);
#endif
void func_002BD820(const unsigned char *, unsigned int);
void func_002BDFF0(float, unsigned char *);
void func_002BE020(const unsigned char *, int);
void func_002BE050(unsigned char *);
int func_002BE080(unsigned char *, int);
void func_002BE0E0(float, unsigned char *);
void func_002BE110(const unsigned char *, int);
void func_002BE140(unsigned char *);
int func_002BE170(unsigned char *, int);
void func_002BE1D0(float, unsigned char *);
void func_002BE200(const unsigned char *, int);
void func_002BE230(unsigned char *);
int func_002BE260(unsigned char *, int);
void func_002BEEE0(float, unsigned char *);
void func_002BEF10(const unsigned char *, int);
void func_002BEF40(unsigned char *);
int func_002BEF70(unsigned char *, int);
void func_002BEFD0(const unsigned char *);
float func_002BF000(float);
void func_002BF990(void);
#endif

#ifndef SW2E_FILE_STAGE_TEX_C
void func_001F44E0(int);
void func_001F48A0(unsigned long long *);
void func_001F4940(void);
void func_001F4B10(unsigned char *, int);
void func_001F4B90(unsigned char *);
void func_001F4CC0(unsigned char *);
void func_001F4DC0(void);
unsigned char func_001F50C0(int *);
void func_001F5150(void);
void func_001F5260(void);
int func_001F52D0(void);
int func_001F5370(unsigned char *);
int func_001F5420(unsigned char *);
int func_001F54B0(unsigned char *);
void func_001F5870(void);
unsigned char func_001F5BC0(unsigned char *, unsigned char *);
unsigned char func_001F5D90(unsigned char *, unsigned char *);
unsigned char *func_001FBB20(unsigned char *, float *, int, int, int);
void func_001FBED0(void);
void func_001FC840(float, unsigned char *, float *);
void func_001FCB10(void);
void func_001FCCB0(float, unsigned char *, float *, unsigned int);
void func_001FCF10(unsigned char *, float *, int, int, int, float);
void func_001FD0B0(unsigned char *, float *, unsigned int, unsigned int, int, float);
#ifndef SW2E_OWN_PROTO_func_001FD4B0
void func_001FD4B0(float, unsigned int, unsigned int, unsigned int);
#endif
void func_001FD5F0(int);
void func_001FD7C0(void);
void func_001FD8F0(void);
#ifndef SW2E_OWN_PROTO_func_001FD9A0
void func_001FD9A0(int);
#endif
void func_001FDB70(void);
void func_001FDD90(unsigned int, int);
int func_001FE030(unsigned int, int);
void func_001FEE00(int);
#endif

#ifndef SW2E_FILE_STAGE_UNITS_C
int func_00206DF0(float *, float *);
void func_002071F0(unsigned char *, float *);
void func_002075A0(float, unsigned char *, float *, int);
unsigned char func_00207CC0(unsigned int, int);
unsigned char *func_00207CE0(unsigned int);
unsigned char *func_00207D00(unsigned int);
unsigned char *func_00207D20(unsigned int);
unsigned char *func_00207D40(int);
unsigned char *func_00207D60(unsigned int);
unsigned int func_00207D80(unsigned int);
unsigned char *func_00207DA0(unsigned int);
unsigned char *func_00207DC0(unsigned int);
void func_00207E90(void);
void func_00207FA0(unsigned int *);
void func_002080E0(void);
void func_00208140(unsigned char *, unsigned int *);
float func_00209BB0(unsigned char *, float *);
float func_00209E00(float *);
int func_0020A710(unsigned char *, unsigned char *);
unsigned char *func_0020B530(unsigned char *, unsigned char *, unsigned char *, unsigned short *);
unsigned char *func_0020B7A0(unsigned char *, unsigned char *, unsigned char *, unsigned short *);
unsigned char *func_0020B890(unsigned char *, unsigned char *, unsigned short *);
unsigned char *func_0020B8F0(unsigned char *, unsigned char *, unsigned short *);
unsigned char *func_0020B960(unsigned char *, unsigned char *, unsigned char *, unsigned short *);
unsigned char *func_0020BA50(unsigned char *, unsigned char *, unsigned short *);
void func_0020BD00(unsigned char *, unsigned char *, unsigned char *);
void func_0020BDE0(unsigned char *, unsigned char *, unsigned char *);
#endif

#ifndef SW2E_FILE_STATUS_PAGES_C
void func_002B31A0(unsigned char *);
void func_002B3360(unsigned char *, unsigned char *);
void func_002B4BA0(int, unsigned char *, int, int, int, int, int);
void func_002B6120(unsigned char *, int, int, int, int, int, int, int, int, unsigned char, unsigned char);
void func_002B6340(unsigned char *, int, int, int, int, int);
void func_002B64D0(unsigned char *, int, int, int, int, int, int, int, int);
void func_002B6A30(unsigned char *, int, int, int, int, int, int, int, int, int, unsigned char, unsigned char);
int func_002B6F80(unsigned char *, unsigned char *, int, int, unsigned char, unsigned char);
int func_002B7200(unsigned char *, int, int, unsigned char, unsigned char, unsigned char);
#ifndef SW2E_OWN_PROTO_func_002B7C30
int func_002B7C30(unsigned char *, int, int, unsigned char, unsigned char, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002B8BC0
int func_002B8BC0(unsigned char *, unsigned char *, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002B9190
int func_002B9190(unsigned char *, unsigned char *, unsigned char, int, int);
#endif
void func_002B9CC0(int);
void func_002B9F40(float *, const float *, const float *);
void func_002B9FF0(float *, const float *);
#endif

#ifndef SW2E_FILE_STRINGS_UNITS_MISC_C
unsigned int *func_0016F9B0(unsigned int *, float *, float *, int, int, int, int);
unsigned int *func_0016FD00(unsigned int *, float *, float *, int, int, int, int);
void func_00173430(unsigned char *);
int func_00174A40(float, unsigned char *, unsigned char *);
void func_0017AA80(unsigned char *, int);
#endif

#ifndef SW2E_FILE_SWIRL_ROUTES_C
int func_00219020(unsigned char *, unsigned char *, int, unsigned char *, int);
void func_00219680(unsigned char *);
int func_00219B20(const float *);
unsigned int *func_00219BE0(unsigned int *, unsigned char *);
void func_002281B0(unsigned int *, unsigned char *);
void func_002284E0(unsigned char *);
void func_0022A0E0(unsigned char *, int, int);
int func_0022A480(unsigned char *, unsigned char *);
void func_0022A6B0(int, int);
void func_0022A780(unsigned char *, unsigned char *, int);
void func_0022A900(int, int, int);
int func_0022A9D0(unsigned char *, unsigned char *, unsigned short *, int);
int func_0022AF70(unsigned char *, unsigned char *);
int func_0022C370(unsigned char *, unsigned char *, float *, float *);
float func_0022C950(const float *, const float *);
int func_0022C9E0(unsigned char *, int, unsigned char *, int *);
#endif

#ifndef SW2E_FILE_SYSTEM_C
void func_00100410(void);
void func_001004B0(void);
void func_00100870(void *, const char *, int);
void func_001008C0(void);
void func_00100980(void);
int func_00100A30(int);
void func_00100AA0(void);
unsigned int func_00100AC0(unsigned int, unsigned int, unsigned int, unsigned int);
unsigned int func_00100B90(unsigned int, unsigned int, unsigned int, unsigned int);
unsigned int func_00100C60(unsigned int, unsigned int, unsigned int, unsigned int);
unsigned int func_00100D00(unsigned int, unsigned int, unsigned int, unsigned int);
void func_00100DA0(void);
void func_00100E10(unsigned char *);
void func_00100ED0(int *, int *);
void func_00100F90(int *, int *);
int func_00100FB0(void);
int func_00100FC0(void);
float func_00100FD0(void);
int func_00100FE0(void);
void func_00100FF0(int);
void func_00101400(int);
void func_00101470(int);
unsigned int *func_001014E0(int);
void func_00101500(unsigned long long *, int, int, unsigned long long, unsigned long long, unsigned long long, unsigned long long, unsigned long long, int);
unsigned long long func_001016A0(int, int, int);
void func_00101740(unsigned long long *, unsigned char *, unsigned short, unsigned short, int);
void func_001017D0(void);
void func_001019F0(void);
void func_00101A80(void);
int func_00101C20(int);
void func_00101C90(int, int);
void func_00102020(void);
void func_00102070(unsigned int *, int);
#ifndef SW2E_OWN_PROTO_func_001020C0
int func_001020C0(void);
#endif
void func_001020D0(void);
void func_001020E0(void);
int func_00102150(int);
void func_00102200(void);
void func_00102290(void);
void func_00102340(void *);
unsigned int func_00102360(int, void *, int *);
void func_00102380(void);
void func_001023E0(void);
#endif

#ifndef SW2E_FILE_TABLE_STUBS_C
int func_003178B0(void);
int func_0033EBE0(void);
int func_003421D0(unsigned int);
int func_00343F90(unsigned int);
int func_00344320(unsigned int);
int func_003456E0(unsigned int);
void func_00345B10(void);
void func_00345F90(void);
int func_003493B0(void);
int func_003495F0(void);
int func_003496D0(void);
void func_0036E420(void);
void func_0036E540(void);
void func_0036E670(void);
void func_0036E8C0(void);
void func_0036EB30(void);
void func_0036ED60(void);
void func_0036EEA0(void);
void func_0036EED0(void);
void func_0036EF90(void);
int func_003C4050(void);
int func_003C4060(void);
int func_003C4070(void);
int func_003C4080(void);
int func_003C4090(void);
int func_003C40A0(void);
int func_003C40B0(void);
int func_003C40C0(void);
int func_003C40D0(void);
int func_003C45B0(void);
int func_003C45C0(void);
int func_003C4620(void);
int func_003C4630(void);
int func_003C4640(void);
int func_003C4650(void);
int func_003C4660(void);
int func_003C4670(void);
int func_003C4680(void);
int func_003C4690(void);
int func_003C46A0(void);
int func_003C46B0(void);
int func_003C46C0(void);
int func_003C4870(void);
int func_003C4880(void);
int func_003C4890(void);
int func_003C4A90(void);
int func_003C4AA0(void);
int func_003C4AB0(void);
int func_003C4AC0(void);
int func_003C4AD0(void);
int func_003C4AE0(void);
int func_003C4AF0(void);
int func_003C4B00(void);
int func_003C4B10(void);
int func_003C4B20(void);
int func_003C4B30(void);
int func_003C4B40(void);
int func_003C4B50(void);
int func_003C4B60(void);
int func_003C4B70(void);
int func_003C4B80(void);
int func_003C4B90(void);
int func_003C4BA0(void);
int func_003C4BB0(void);
int func_003C4BC0(void);
int func_003C4BD0(void);
int func_003C4BE0(void);
int func_003C4BF0(void);
int func_003C4C00(void);
int func_003C4C10(void);
int func_003C4C20(void);
int func_003C4C30(void);
int func_003C4C40(void);
int func_003C4C50(void);
int func_003C4C60(void);
int func_003C4C70(void);
int func_003C4C80(void);
int func_003C4C90(void);
int func_003C4CA0(void);
int func_003C4CB0(void);
int func_003C4CC0(void);
int func_003C4CD0(void);
int func_003C4CE0(void);
int func_003C4CF0(void);
int func_003C4D00(void);
int func_003C4D10(void);
int func_003C4D20(void);
int func_003C4D30(void);
int func_003C4D40(void);
int func_003C4D50(void);
int func_003C4D60(void);
int func_003C4D70(void);
int func_003C4D80(void);
int func_003C4D90(void);
int func_003C4DA0(void);
int func_003C4DB0(void);
int func_003C4DC0(void);
int func_003C4DD0(void);
int func_003C4DE0(void);
int func_003C4DF0(void);
int func_003C4E00(void);
int func_003C4E10(void);
int func_003C4E20(void);
int func_003C4F10(void);
int func_003C4F20(void);
int func_003C4F30(void);
int func_003C4F40(void);
int func_003C4F50(void);
int func_003C4F60(void);
int func_003C4F70(void);
int func_003C4F80(void);
int func_003C4F90(void);
int func_003C4FA0(void);
int func_003C4FB0(void);
int func_003C4FC0(void);
int func_003C4FD0(void);
int func_003C4FE0(void);
int func_003CF0A0(void);
int func_003CF0B0(void);
int func_003CF0C0(void);
int func_003CF0D0(void);
int func_003CF0E0(void);
int func_003CF0F0(void);
int func_003CF100(void);
int func_003CF110(void);
int func_003CF120(void);
int func_003CF130(void);
int func_003CF430(void);
int func_003CF440(void);
int func_003CF450(void);
int func_003CF460(void);
int func_003CF470(void);
int func_003CF480(void);
int func_003CF490(void);
int func_003CF4A0(void);
int func_003CF4B0(void);
int func_003CF4C0(void);
int func_003CF4D0(void);
int func_003CF4E0(void);
int func_003CF4F0(void);
int func_003CF5E0(void);
int func_003CF5F0(void);
int func_003CF600(void);
int func_003CF610(void);
int func_003CF620(void);
int func_003CF630(void);
int func_003CF640(void);
int func_003CF650(void);
int func_003CF660(void);
int func_003CF670(void);
int func_003CF680(void);
int func_003CF690(void);
int func_003CF6A0(void);
int func_003CF6B0(void);
int func_003CF6C0(void);
int func_003CF7A0(void);
int func_003CF7B0(void);
int func_003CF7C0(void);
int func_003CF7D0(void);
int func_003CF7E0(void);
int func_003CF910(void);
int func_003CF920(void);
int func_003CF930(void);
int func_003CFCE0(void);
int func_003CFCF0(void);
int func_003CFD00(void);
int func_003CFD10(void);
int func_003CFD20(void);
int func_003CFD30(void);
int func_003CFD40(void);
int func_003CFD50(void);
int func_003CFD60(void);
int func_003CFD70(void);
int func_003CFD80(void);
int func_003CFD90(void);
int func_003CFEF0(void);
int func_003CFF00(void);
int func_003CFF10(void);
int func_003CFF20(void);
int func_003CFF30(void);
int func_003CFF40(void);
int func_003CFF50(void);
int func_003CFF60(void);
int func_003D0080(void);
int func_003D0090(void);
int func_003D00A0(void);
int func_003D00B0(void);
int func_003D00C0(void);
int func_003D2F70(void);
#endif

#ifndef SW2E_FILE_TACTICS_C
void func_0036DCE0(unsigned int, unsigned int, int);
unsigned int func_0036DD30(unsigned int, unsigned int);
void func_0036DD90(unsigned int, unsigned int, unsigned int);
unsigned int func_0036DE00(unsigned int, unsigned int);
void func_0036DE60(unsigned int, unsigned int);
void func_0036DED0(unsigned int, unsigned int);
void func_0036DF30(unsigned int, unsigned int);
int func_0036DFA0(unsigned int, unsigned int);
void func_0036E010(unsigned char *);
void func_0036E040(void);
void func_0036E080(void);
void func_0036E170(void);
void func_0036E260(void);
void func_0036E310(void);
void func_0036E430(unsigned int);
void func_0036E550(int);
void func_0036EA60(unsigned int, unsigned int);
void func_0036EC10(unsigned int);
void func_0036ED70(unsigned int);
int func_0036EFC0(int);
int func_0036F090(int);
int func_0036F1E0(unsigned int, int);
int func_0036F290(unsigned int, unsigned int);
int func_0036F320(unsigned int);
int func_0036F390(unsigned int, unsigned int);
int func_0036F420(unsigned int, unsigned int);
unsigned int func_0036F4B0(unsigned int, unsigned int);
int func_0036F520(unsigned int, unsigned int);
int func_0036F5E0(unsigned int);
int func_0036F600(int);
int func_0036F610(int);
int func_0036F620(void);
int func_0036F6A0(unsigned int, unsigned int, unsigned int *, int);
int func_0036F810(void);
int func_0036F870(void);
int func_0036F8C0(void);
int func_0036F900(void);
void func_0036F990(unsigned int, unsigned int, unsigned int);
void func_0036FAC0(unsigned int, unsigned int);
void func_0036FBE0(int, unsigned int, unsigned int);
void func_0036FC20(void);
unsigned int func_0036FC60(void);
int func_0036FC90(void);
unsigned int func_0036FCD0(void);
unsigned int func_0036FD00(void);
void func_0036FD30(unsigned int, unsigned int);
unsigned int func_0036FD70(unsigned int);
void func_0036FDA0(unsigned char *);
void func_0036FDD0(void);
void func_0036FE10(void);
void func_0036FE80(void);
void func_0036FEA0(void);
void func_0036FEE0(void);
#endif

#ifndef SW2E_FILE_TARGET_GAUGE_C
int func_00248120(int, int);
void func_002490A0(int, int);
void func_002492C0(void);
void func_00249390(int, unsigned char);
void func_00249670(int, unsigned char, int);
void func_00249AD0(int, unsigned char);
void func_0024A270(int, unsigned char);
void func_0024A400(int, unsigned char);
void func_0024BA10(int);
#endif

#ifndef SW2E_FILE_TERRAIN_HITS_C
void func_0020AD40(unsigned char *, unsigned char *);
void func_0020AEA0(unsigned char *, unsigned char *);
void func_0020AFF0(unsigned char *, unsigned char *);
void func_0020B110(unsigned char *, unsigned char *);
void func_0020B2B0(unsigned char *, unsigned char *);
void func_0020B410(unsigned char *, unsigned char *);
void func_0020C080(unsigned char *, float *, unsigned char *);
void func_0020CE90(unsigned char *, unsigned char *, unsigned char *);
void func_0020CFF0(unsigned char *);
void func_0020D260(unsigned char *);
void func_0020D5C0(unsigned char *, int);
void func_0020D6D0(unsigned char *, int);
void func_0020DBD0(unsigned char *, int);
void func_0020DC80(unsigned char *, int);
void func_002E1A20(unsigned char *);
int func_002E1EF0(unsigned char *);
int func_002E2140(unsigned char *);
int func_002E23A0(unsigned char *);
int func_002E2600(unsigned char *);
int func_002E2A70(unsigned char *);
int func_002E2C90(unsigned char *);
int func_002E2EB0(unsigned char *);
int func_002E34D0(unsigned char *);
int func_002E36D0(unsigned char *);
void func_002E41F0(unsigned char *, int);
int func_002E4340(unsigned char *);
unsigned int func_002E45B0(float, int *);
unsigned int func_002E47B0(float, int *, int);
unsigned int func_002E49A0(unsigned char *);
#endif

#ifndef SW2E_FILE_TEXT_DRAW_C
void func_00144080(void *);
void func_00144540(void *);
void func_00144920(void *);
void func_00144D20(void *);
void func_001458A0(void *);
void func_00145F10(void *);
void func_00145F50(int);
unsigned int func_00145FB0(void *, unsigned int);
void func_00145FF0(void *);
#ifndef SW2E_OWN_PROTO_func_00146270
void func_00146270(const unsigned char *, int, int, int, int);
#endif
int func_00146B40(const unsigned char *, int, int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_00146CA0
int func_00146CA0(float, const unsigned char *);
#endif
int func_00146D00(float, const unsigned char *, int);
int func_00146D80(const unsigned char *, int *, int *);
int func_00147070(const unsigned char *);
int func_00147160(const unsigned char *, unsigned char *, int, int *, int *);
int func_00147520(float, const unsigned char *, unsigned char *, int, int *, int *);
#endif

#ifndef SW2E_FILE_TEXT_WINDOW_C
#ifndef SW2E_OWN_PROTO_func_001AE550
int func_001AE550(float, void *, short *, unsigned char *, int);
#endif
void func_001AE9F0(int, const char *, int);
void func_001AEDB0(int, int, int, int);
void func_001AEDE0(int, int);
void func_001AEE10(int, int, int);
void func_001AEE40(int, unsigned char, unsigned char, unsigned char, unsigned char);
void func_001AEE80(int);
void func_001AF420(unsigned char *);
void func_001AF4D0(unsigned char *);
void func_001AF8D0(unsigned char *);
void func_001AFA70(unsigned char *);
void func_001AFC50(int);
void func_001AFC70(int, unsigned int);
void func_001AFE20(int);
void func_001AFEC0(int);
void func_001AFFB0(int);
int func_001B0050(void *, int);
void func_001B0310(void);
void func_001B06B0(void *);
void func_001B0B50(void *);
void func_001B0EC0(void *);
void func_001B25A0(void *, int);
void func_001B3070(void *);
void func_001B3A90(void *);
void func_001B4460(void *, int);
void func_001B47A0(void *, int);
void func_001B4D10(void *, int);
void func_001B5400(void *, int);
void func_001B7270(void *);
void func_001B7D20(void *, int);
void func_001B8800(const char *, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_001B8890
void func_001B8890(const char *, int, int, int, int);
#endif
void func_001B8920(const char *, int *, int *);
void func_001B8980(void);
void func_001B8AF0(void);
void func_001B8BB0(void);
void func_001B8BF0(void);
void func_001B8C20(int);
void func_001B8D10(void);
void func_001B8D40(void);
void func_001B8D70(void);
void func_001B8F30(void);
int func_001B8F60(unsigned char, unsigned char, unsigned char);
void func_001B9000(void);
void func_001B9200(void);
void func_001B9230(void);
void func_001B9260(void);
#endif

#ifndef SW2E_FILE_TEXTURE_C
void func_00106840(float);
void func_00106880(void);
void func_001068B0(float);
void func_001068F0(void *, int, int, int, int, int, int, int);
int func_00106980(int);
int func_001069C0(int, int);
int func_00106AA0(int, int *, int *);
unsigned long long func_00106C50(unsigned long long, unsigned long long);
unsigned long long func_00106C90(unsigned long long, int);
unsigned long long func_00106CD0(int, int, int, int, int, int);
int func_00106E00(const unsigned char *);
int func_00106E90(const unsigned char *);
unsigned char *func_00106F10(unsigned char *);
unsigned int func_00106F20(unsigned char *);
unsigned int func_00106F40(unsigned char *);
unsigned long long func_00106F60(unsigned char *, unsigned char *, int, int *);
unsigned long long func_00107140(unsigned char *, unsigned char *, int, int, int, int, int, int *);
unsigned long long func_001072A0(unsigned char *, int, int, int, int, int, int, int *, int *);
unsigned long long func_001073E0(unsigned char *, int, int, int *, int *);
unsigned long long func_00107420(unsigned char *, int, int, int, int, int, int);
unsigned long long func_00107440(unsigned char *, int, int);
unsigned long long func_00107480(unsigned char *, int, int);
#endif

#ifndef SW2E_FILE_TRAIL_BOX_HITS_C
void func_00208980(unsigned char *, void *, int);
void func_00209190(float *, float *, unsigned char, int);
int func_002093E0(unsigned char *, float *, int, int);
void func_0020A970(unsigned char *, unsigned char *, int);
void func_0020AB00(unsigned char *, unsigned char *, int);
unsigned char *func_0020B600(unsigned char *, unsigned char *, unsigned short *);
void func_0020C4D0(unsigned char *, unsigned char *);
void func_0020E740(int, int, int, int, unsigned int);
void func_0020EFF0(float, unsigned char *);
void func_0020F1D0(float, float, float *, float *, int);
void func_0020F690(void);
void func_00217C40(int);
void func_002181A0(int, int);
void func_00218350(int);
#endif

#ifndef SW2E_FILE_TRAIL_FX_C
unsigned int *func_00208530(unsigned int *);
void func_00208550(void);
unsigned char *func_002087A0(void);
void func_00208820(unsigned char *, unsigned int *, unsigned int *, unsigned char);
void func_002088C0(unsigned char *);
void func_00208FF0(void);
int func_00209160(void);
float func_00209310(float *, int, float *);
void func_0021A320(void);
#endif

#ifndef SW2E_FILE_TROOP_AI_C
void func_00201780(unsigned char *);
void func_002018B0(unsigned char *);
void func_00201910(unsigned char *);
void func_00201C30(unsigned char *);
void func_00201CA0(unsigned char *);
void func_00201D30(unsigned char *);
void func_00201E30(unsigned char *);
int func_00202B00(unsigned char *);
int func_00202EB0(unsigned char *);
int func_00202F40(unsigned char *);
void func_002034F0(unsigned char *);
void func_00203600(unsigned char *);
void func_00203660(unsigned char *);
void func_002036F0(unsigned char *);
void func_002037D0(unsigned char *);
void func_00203930(unsigned char *);
void func_00203F90(unsigned char *);
void func_00204BB0(unsigned char *);
void func_00204C50(unsigned char *);
void func_00204C90(unsigned char *, void *, unsigned int);
void func_00204CB0(unsigned char *, const float *);
void func_00204CD0(unsigned char *, unsigned int);
void func_00204D00(unsigned char *, int);
void func_00204D20(unsigned char *);
void func_00204DB0(unsigned char *, int);
void func_00204EA0(unsigned char *);
unsigned int func_002051A0(unsigned char *);
int func_002051F0(unsigned char *, int);
int func_00205360(int, int, int, unsigned char *, unsigned char *, int *);
int func_00205480(unsigned char *);
void func_00206480(unsigned char *, unsigned char *, int);
int func_00206B80(unsigned char *);
int func_00206C70(unsigned char *);
void func_0027AE70(unsigned char *);
void func_0027AEF0(unsigned char *, int);
void func_0027AF30(unsigned char *, unsigned char *);
int func_0027B050(unsigned char *, unsigned char *);
void func_0027B1B0(unsigned char *);
void func_0027B2D0(unsigned char *);
void func_0027B610(unsigned char *);
void func_0027B6B0(unsigned char *);
void func_0027B730(unsigned char *);
void func_0027B970(unsigned char *);
void func_0027B9F0(unsigned char *);
void func_0027BAF0(unsigned char *);
int func_0027BE70(unsigned char *);
void func_0027C1D0(unsigned char *);
void func_0027C3E0(unsigned char *);
void func_0027C420(unsigned char *);
void func_0027C460(unsigned char *);
void func_0027C550(unsigned char *);
void func_0027C610(unsigned char *);
void func_0027C9C0(unsigned char *);
void func_0027CA60(unsigned char *, int);
void func_0027CAF0(unsigned char *);
void func_0027CC10(unsigned char *);
void func_0027CCF0(unsigned char *);
int func_0027D050(unsigned char *, unsigned char *);
void func_0027D1A0(unsigned char *);
void func_0027D2C0(unsigned char *);
int func_0027D6B0(unsigned char *, int);
int func_0027DC00(unsigned char *, unsigned char *);
void func_0027DC40(unsigned char *);
void func_0027DC90(unsigned char *);
void func_0027DDE0(void);
#ifndef SW2E_OWN_PROTO_func_0027DE50
int func_0027DE50(int, unsigned char *, unsigned char *, int);
#endif
#ifndef SW2E_OWN_PROTO_func_0027DEA0
void func_0027DEA0(int, int);
#endif
#endif

#ifndef SW2E_FILE_TROOP_AI2_C
void func_00238090(unsigned char *);
void func_00238570(unsigned char *);
void func_00238630(unsigned char *, int);
int func_00238DE0(unsigned char *, int);
void func_00239780(unsigned char *, int);
int func_00239830(unsigned char *);
void func_002398A0(unsigned char *);
void func_00239940(unsigned char *);
void func_00239980(unsigned char *);
#endif

#ifndef SW2E_FILE_TROOP_AI3_C
int func_002B00D0(unsigned char *);
void func_002B0180(unsigned char *, int);
int func_002B0210(unsigned char *, int, int);
void func_002B0320(unsigned char *);
int func_002B0460(unsigned char *);
void func_002B0670(unsigned char *);
void func_002B08F0(unsigned char *);
int func_002B0910(unsigned char *);
void func_002B0980(unsigned char *);
void func_002B0A20(unsigned char *, unsigned char *);
void func_002B0AC0(unsigned char *);
void func_002B0E40(unsigned char *);
void func_002B0EE0(unsigned char *);
void func_002B1040(unsigned char *, int);
void func_002B10D0(unsigned char *);
void func_002B1350(unsigned char *);
void func_002B1630(unsigned char *, unsigned char *);
void func_002B18D0(unsigned char *);
void func_002B1BB0(unsigned char *);
void func_002B1F90(unsigned char *);
void func_002B27A0(unsigned char *);
void func_002B3740(unsigned char *, unsigned char *);
void func_002B3820(unsigned char *);
void func_002B3B00(unsigned char *);
void func_002B3BF0(unsigned char *);
void func_002B3C30(unsigned char *);
#endif

#ifndef SW2E_FILE_TROOP_MISC_C
int func_001F02F0(unsigned char *);
int func_001F03E0(unsigned char *);
#ifndef SW2E_OWN_PROTO_func_001F0520
unsigned char func_001F0520(unsigned char *);
#endif
#ifndef SW2E_OWN_PROTO_func_001F0540
unsigned int func_001F0540(unsigned int);
#endif
int func_001F0570(unsigned int);
int func_001F0600(unsigned char *, unsigned char *);
int func_001F0C50(unsigned int);
unsigned char func_001F0FC0(unsigned char *);
int func_001F1060(unsigned char);
int func_001F10D0(char);
int func_001F1140(char, int);
void func_001F11E0(unsigned char, float *);
int func_001F1280(void);
int func_001F1300(unsigned char *);
float func_001F1360(unsigned char *, int);
void func_001F1370(unsigned char *, int, unsigned int *);
void func_001F1470(unsigned char *, int, int, float *);
unsigned char *func_001F14E0(unsigned char *);
unsigned char *func_001F15B0(int, int);
int func_001F15E0(unsigned char *);
void func_001F1640(unsigned char *, short *);
int func_001F1770(unsigned char *, unsigned char, unsigned int);
int func_001F1790(unsigned char *, unsigned char *);
int func_001F17B0(unsigned char *, unsigned int);
#ifndef SW2E_OWN_PROTO_func_001F17D0
void func_001F17D0(unsigned char *, unsigned int, unsigned char);
#endif
void func_001F1870(unsigned char *, unsigned int, unsigned int);
void func_001F1910(unsigned char *);
void func_001F1A30(unsigned char *);
int func_001F1B90(unsigned char *);
unsigned int func_001F1C00(unsigned char *, unsigned int);
void func_001F1C70(void);
void func_001F1D50(void);
void func_001F1E90(void);
void func_001F1EC0(unsigned int *, unsigned int, int);
void func_001F20E0(unsigned int, int);
void func_001F2130(void);
int func_001F2240(float);
void func_001F23A0(void);
int func_001F2450(void);
int func_001F24C0(void);
int func_001F2680(int);
void func_001F27D0(int);
void func_001F2810(int);
int func_001F2880(unsigned int);
int func_001F29E0(void);
int func_001F2A00(void);
int func_001F2AD0(void);
int func_001F2AF0(void);
float func_001F2B70(unsigned char *);
float func_001F2BB0(unsigned char *);
void func_001F2BF0(unsigned char *);
int func_001F2C60(unsigned char *);
void func_001F2CE0(unsigned char *);
void func_001F2EF0(unsigned char *);
void func_001F3320(int, int);
void func_001F3340(int, int);
int func_001F3700(float, float *);
void func_001F3930(unsigned char *);
int func_001F3FC0(float, float *, float *, int);
int func_001F4580(float *, float *);
int func_001F45B0(float *, float *);
unsigned char func_001F4870(unsigned int);
void func_001F4FB0(int, int);
unsigned int func_001F4FF0(int, int);
void func_001F5020(void);
int func_001F5060(int, int);
void func_001F5090(int, int, int);
float func_0029DEF0(float *, int);
#endif

#ifndef SW2E_FILE_TROOP_MOVES_C
void func_00201990(unsigned char *);
void func_00202000(unsigned char *);
void func_00202410(unsigned char *);
int func_00202610(unsigned char *);
int func_002027F0(unsigned char *);
int func_00202C50(unsigned char *);
void func_002040C0(unsigned char *);
void func_00204300(unsigned char *);
void func_00204920(void);
void func_00204B60(unsigned char *, unsigned int);
void func_00204BF0(unsigned char *);
int func_00204F70(unsigned char *);
int func_00206290(unsigned char *);
int func_00206590(unsigned char *);
int func_00206950(unsigned char *);
int func_00207830(unsigned char *);
#endif

#ifndef SW2E_FILE_TROOP_MOVES2_C
int func_0022CDA0(unsigned char *, unsigned long long *, int);
int func_0022CE30(unsigned char *, unsigned long long *);
void func_00237740(unsigned char *);
int func_00237800(unsigned char *);
void func_00237910(unsigned char *);
void func_00237B70(unsigned char *);
int func_00238200(unsigned char *);
int func_00238710(unsigned char *);
void func_002392D0(unsigned char *, int);
void func_0023F730(unsigned char *, void *, unsigned int);
void func_0023FA40(unsigned char *, void *, unsigned int);
void func_0023FD60(unsigned char *, void *, unsigned int);
#endif

#ifndef SW2E_FILE_TROOP_STATS_C
void func_001EC650(unsigned char *);
int func_001ECEA0(unsigned char *, int);
#endif

#ifndef SW2E_FILE_TROOP_TARGETS_C
int func_0027BB70(float, unsigned char *, unsigned char *);
void func_0027C030(unsigned char *);
void func_0027C210(unsigned char *, int);
int func_0027C690(float, unsigned char *, unsigned char *);
int func_0027CD70(float, unsigned char *, unsigned char *);
int func_0027D340(float, unsigned char *, unsigned char *);
void func_0027DF90(unsigned char, unsigned short *, unsigned short *, float *, float *);
int func_0027E030(unsigned char *, unsigned char *);
void func_002861D0(unsigned long long, unsigned char *, int, int, int, int);
void func_00286230(unsigned char *, int, int, int, unsigned char);
void func_00286420(int, int, int, int, int, int, unsigned char *, int);
void func_00288660(int, int, int, int, int, int, int);
char *func_0028CC20(unsigned char, unsigned char, int, char *);
#endif

#ifndef SW2E_FILE_UI_LAYOUTS_C
void func_002B3CF0(int);
#endif

#ifndef SW2E_FILE_UI_MISC2_C
unsigned char *func_002C3DC0(int);
unsigned char func_002C4220(int, unsigned char *);
unsigned char *func_002C44F0(void);
unsigned char *func_002C4500(void);
void func_002C4530(unsigned int *);
void func_002C4570(void);
void func_002C45C0(void);
void func_002C4600(const void *);
int func_002C4630(int, unsigned char *, unsigned char);
unsigned char *func_002C4B70(unsigned char *);
unsigned char *func_002C4BB0(unsigned char *);
void func_002C4BF0(void);
void func_002C4C00(void);
#ifndef SW2E_OWN_PROTO_func_002C4C50
void func_002C4C50(float, char *, int, int, int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002C4D60
void func_002C4D60(float, char *, int, int, int, int, int);
#endif
void func_002C4E40(float, char *, int, int, int, int, int, int);
#ifndef SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(float, char *, int, int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002C5020
void func_002C5020(float, char *, int, int, int, int, int);
#endif
#ifndef SW2E_OWN_PROTO_func_002C5160
void func_002C5160(float, char *, int, int, int, int, int, int);
#endif
void func_002C5930(int, unsigned int, int, int, int, int, int, int, int);
unsigned char *func_002C5980(int, unsigned int);
void func_002C59F0(void);
void func_002C5A30(void);
void func_002C5A60(void);
void func_002C5A90(unsigned char *);
void func_002C5AC0(float, unsigned char *, int, int, int, int);
unsigned int func_002C5AE0(unsigned char *);
unsigned int func_002C5C10(int);
#endif

#ifndef SW2E_FILE_UI_PARTS_C
int func_001A2970(int);
void func_001A29C0(int, unsigned char *);
void func_001A2A90(int, unsigned char *);
void func_001A2B40(unsigned char *, int, int, int, int, int, int, int, int, int);
void func_001A3460(int, int, int, int, int, int, int, int, int, int);
void func_001A3600(unsigned char *, int, int, int, int, int, int);
void func_001A3C20(int, int, int, int, int, int, int);
void func_001A3D20(unsigned char *, int, int, int, int, int, int);
void func_001A4340(int, int, int, int, int, int, int);
void func_001A4440(unsigned char *, int, int, int, int, int, int);
void func_001A4780(unsigned char *, int, int, int, int, int, int, int);
void func_001A4C40(unsigned char *, int, int, int, int, int, int, int, int);
void func_001A5060(unsigned char *, int, int, int, int, int, int);
void func_001A53D0(unsigned char *, int, int, int, int, int, int);
void func_001A55D0(int, int, int, int, int, int, int);
void func_001A5690(unsigned char *, int, int, int, int, int, int);
void func_001A5890(int, int, int, int, int, int, int);
void func_001A5950(unsigned char *, int, int, int, int, int, int);
void func_001A5B50(int, int, int, int, int, int, int);
void func_001A5C10(unsigned char *, int, int, int, int, int, int);
void func_001A5E10(int, int, int, int, int, int, int);
void func_001A5ED0(unsigned char *, int, int, int, int, int, int);
void func_001A60D0(int, int, int, int, int, int, int);
void func_001A6190(unsigned char *, int, int, int, int, int, int);
void func_001A6390(int, int, int, int, int, int, int);
void func_001A6450(unsigned char *, int, int, int, int, int, int);
void func_001A6650(int, int, int, int, int, int, int);
void func_001A6710(unsigned char *, int, int, int, int, int, int);
void func_001A6910(int, int, int, int, int, int, int);
void func_001A69D0(unsigned char *, int, int, int, int, int, int);
void func_001A6BD0(int, int, int, int, int, int, int);
void func_001A6C90(unsigned char *, int, int, int, int, int, int);
void func_001A6E90(int, int, int, int, int, int, int);
void func_001A6F50(unsigned char *, int, int, int, int, int, int);
void func_001A7150(int, int, int, int, int, int, int);
void func_001A7210(unsigned char *, int, int, int, int, int, int);
void func_001A7410(int, int, int, int, int, int, int);
void func_001A74D0(int, int, int, int, int, int, int);
void func_001A76E0(int, int, int, int, int, int, int);
void func_001A78F0(unsigned char *, int, int, int, int, int, int);
void func_001A7CD0(int, int, int, int, int, int, int);
void func_001A7DC0(const char *, int, int);
void func_001A7ED0(unsigned char *, int, int, int, const unsigned int *, const unsigned int *, int, float, float, float);
void func_001A84A0(float, float, float, int, int, int, const unsigned int *, const unsigned int *, int, int);
#ifndef SW2E_OWN_PROTO_func_001A85D0
void func_001A85D0(float, float, float, int, int, int, int, int, int, int);
#endif
void func_001A8600(unsigned char *, int, int, int, const unsigned int *, const unsigned char *, const unsigned char *, int, int, unsigned char, unsigned char, float, float, float, float);
void func_001A8CF0(float, float, float, float, int, int, int, const unsigned int *, const unsigned char *, const unsigned char *, int, unsigned char, unsigned char, int);
#ifndef SW2E_OWN_PROTO_func_001A8EB0
void func_001A8EB0(float, float, float, float, int, int, int, int, int, int, int, int, unsigned char, unsigned char);
#endif
#endif

#ifndef SW2E_FILE_UNIT_C
void func_001508F0(void *, unsigned int);
void func_00150910(void *, unsigned int);
void func_00150930(void *);
void func_00150A10(void *);
void func_00150B20(void *);
void func_00150BB0(void *);
int func_00150C50(void *);
int func_00150E10(void *);
int func_00150FD0(void *, void *, unsigned short);
int func_001511C0(void *, void *, unsigned char);
void func_001512F0(void *);
void func_001514C0(void *);
void func_00151A90(void *, int);
int func_00151C60(void *);
int func_00151CF0(void *);
int func_00151D60(void *);
int func_00151DE0(void *, const unsigned int *);
int func_00151EB0(void *, unsigned char *, unsigned int, float *);
int func_00152190(void *, unsigned char *, unsigned char *);
void func_00152250(void *, unsigned short *, unsigned char *, int, unsigned short);
void func_001523C0(void *);
int func_00152410(void *, int);
int func_001524D0(void *, void *, unsigned char *);
int func_00152560(void *, void *, unsigned char *, float *, int *);
int func_00152840(void *, void *, unsigned char *);
void func_00152EE0(void *, void *);
void func_00153110(void *, float *);
void func_00153190(void *);
void func_001531B0(void *);
int func_00153230(void *, void *, unsigned char *, float *, short, int, int);
int func_00153610(void *, unsigned char *, unsigned int, float *, unsigned char *, int, int *);
int func_00153990(void *, void *, unsigned char *);
void func_00153AB0(void *, unsigned char *, float *);
void func_00153B30(void *, void *, unsigned char *, float *);
void func_00153C40(void *, unsigned char *, float *, unsigned short);
int func_00153DA0(void *, void *, unsigned char *);
int func_00153E50(void *, void *, unsigned char *, int, float *, short, int);
void func_00155140(void *, void *, unsigned char *, const float *);
void func_00155260(void *, unsigned char *, const unsigned int *);
int func_00155310(float, float, void *);
int func_00155360(float, float, void *);
int func_00155980(float, void *);
int func_00155A80(float, void *);
int func_00155B20(void *);
void func_00155DB0(void *, unsigned char *);
void func_00155E50(void *);
void func_00155EF0(float, void *);
void func_00155F70(void *, float *);
float func_00155FD0(void *, unsigned char *);
void func_00156070(void *);
void func_00156720(void *);
void func_00156AF0(void *, unsigned short);
int func_001578D0(void *, int *, int *);
void func_00157B60(void *, int, int);
float func_00157EE0(void *, float *);
void func_001580D0(void *, short, unsigned char *);
void func_00158270(void *, unsigned char *, unsigned char *);
void func_00158420(void *, unsigned char *, unsigned char *, const float *);
void func_00158540(void *, unsigned char *, unsigned char *, const float *);
void func_00158660(void *, int);
void func_001589B0(void *, unsigned char, unsigned char);
void func_00158CD0(void *, unsigned int);
int func_00158D90(void *);
void func_00158E00(void *);
void func_00158FB0(float, void *);
void func_001595B0(void *);
void func_00159650(float, void *, unsigned char *);
void func_001596F0(float, void *, int, int);
int func_0015ABD0(float, void *);
void func_0015BEA0(float, void *);
void func_0015C2A0(float, void *);
void func_0015DE30(float, void *);
int func_0015E890(int *, int);
int func_0015E8F0(unsigned int);
void func_0015EA30(void *, void *, unsigned char *, short, int, int, int);
int func_0015ED30(void *, int);
void func_0015EE10(float, float, void *);
void func_0015FB50(void *, unsigned short);
void func_0015FB70(void *);
void func_0015FBD0(void *, void *);
void func_0015FD70(void *);
int func_0015FD90(unsigned int *, unsigned char *, unsigned char);
#endif

#ifndef SW2E_FILE_UNIT_DAMAGE_C
int func_001CD060(unsigned char *, unsigned char *, unsigned char *, float *, unsigned char *, unsigned int, int, int, int, int);
int func_002486A0(int, int, unsigned char *, unsigned char *, unsigned char *);
void func_0025AD70(int, unsigned char *, int, int, int);
#endif

#ifndef SW2E_FILE_UNIT_FX_C
void func_0023EF50(unsigned char *);
void func_0023EF90(unsigned char *, void *, unsigned int, unsigned char, unsigned char);
void func_0023F2C0(unsigned char *, void *, unsigned int, unsigned char *);
int func_00240000(int, unsigned char *, unsigned char, void *, int, unsigned int, unsigned int, unsigned int, int);
int func_00240120(int, unsigned char *, void *, unsigned int, unsigned int, unsigned int);
void func_002401C0(unsigned char *, void *, int);
void func_00240280(void *);
void func_002402C0(void *);
void func_00240300(void *);
void func_00240360(void);
int func_00240420(unsigned int);
void func_00240450(unsigned int, unsigned char *);
void func_002404F0(unsigned int, unsigned char *);
void func_002405A0(unsigned int, unsigned char *);
void func_00240640(unsigned int, unsigned char *);
void func_002406D0(unsigned int);
void func_00240790(unsigned int, unsigned int);
unsigned char *func_00240CA0(unsigned char *);
#endif

#ifndef SW2E_FILE_UNIT_GAUGES_C
int func_002711F0(unsigned char *);
int func_00271210(unsigned char *);
int func_00271280(unsigned char *);
int func_00271300(unsigned char *);
float func_00271360(int);
float func_00271380(int);
int func_002713A0(unsigned char *);
unsigned short func_00271440(unsigned char *);
int func_00271540(unsigned char *);
int func_002715C0(unsigned char *);
void func_00272110(void);
unsigned char *func_00272160(void);
unsigned char *func_002721A0(int);
void func_002721F0(unsigned char *, unsigned int);
void func_002722C0(float);
void func_00272310(void);
void func_00272780(unsigned char *);
void func_002727F0(void);
void func_00272810(unsigned char *);
void func_002728A0(unsigned char *);
void func_00272930(unsigned char *);
void func_002729E0(unsigned char *);
void func_00272B60(unsigned char *);
void func_00272C00(unsigned char *);
void func_00272C60(float, unsigned char *);
void func_00272C80(unsigned char *);
void func_00272D00(unsigned char *);
int func_00272D50(unsigned char *);
int func_00272E40(unsigned char *);
int func_00272ED0(unsigned char *, unsigned char *);
int func_00273010(unsigned char *);
int func_002730E0(unsigned char *);
int func_002731E0(unsigned char *);
int func_002732F0(unsigned char *);
int func_00273420(unsigned char *);
int func_00273560(unsigned char *, unsigned char *);
int func_00273620(unsigned char *, unsigned char *);
int func_00273940(unsigned char *);
int func_00273A20(unsigned char *);
void func_00273AB0(void);
void func_002743E0(void);
unsigned int func_002744C0(void);
void func_00274A10(void);
#endif

#ifndef SW2E_FILE_UNIT_LIGHT_C
void func_0027A210(unsigned char *);
#endif

#ifndef SW2E_FILE_UNIT_SETUP_C
void func_00164680(void *);
void func_001646C0(void *, unsigned char);
void func_00164990(void *);
void func_001649C0(void *);
unsigned char *func_00164A80(int);
unsigned char *func_00164AE0(int);
int func_00164B40(void *, int);
int func_00164DA0(void *, int);
int func_00165180(void *, int, int);
void func_00165560(void *);
#ifndef SW2E_OWN_PROTO_func_001656E0
int func_001656E0(void *, int, int, unsigned char, unsigned char, unsigned char, unsigned char, int);
#endif
#ifndef SW2E_OWN_PROTO_func_00165C60
int func_00165C60(void *, int, int, unsigned int, unsigned int, unsigned int, unsigned int, int);
#endif
void func_00166080(void *, unsigned char, unsigned char);
void func_001660C0(void *, float *);
void func_00166160(void *);
void func_00166510(float, void *);
void func_00166A00(void *);
void func_00167730(void *);
void func_00167AB0(void *);
void func_00168190(void *);
void func_00168400(int, unsigned char *, int, float);
int func_001684C0(float, int, unsigned char *, int, int, int, unsigned short);
int func_00168730(void *, unsigned char *, int);
void func_001687C0(void *, unsigned char *, int, int, int);
void func_001688D0(void *);
void func_001698D0(void *, int);
void func_0016A0D0(void *, float *, unsigned char);
#ifndef SW2E_OWN_PROTO_func_0016A170
float *func_0016A170(void *, int);
#endif
unsigned char *func_0016A190(void *, unsigned int);
void func_0016A1C0(void *);
int func_0016A210(void *, void *, unsigned char *);
int func_0016A340(void *, unsigned char *);
int func_0016A3D0(void *, void *, unsigned char *);
void func_0016A6E0(void *, unsigned char *, void *, short);
void func_0016A820(void *, short);
void func_0016A8A0(void *, void *, unsigned char *, int, void *);
int func_0016AA60(void *, void *, unsigned char *, void *, short *, unsigned char);
void func_0016AFE0(void *, unsigned char);
void func_0016B230(void *, unsigned char);
void func_0016B4A0(void *);
int func_0016B550(void *, unsigned char *, float *);
int func_0016B630(unsigned char *, void *, float *);
int func_0016B720(float, void *, float *, float *);
int func_0016B850(float, float, void *, float *, void *, float *);
int func_0016B9B0(void *, void *, unsigned char *, unsigned char);
void func_0016BD30(void *);
void func_0016BD80(void *, void *, unsigned char);
void *func_0016BE40(void *);
int func_0016BE50(void *, float *);
float func_0016BF10(void *);
void func_0016BFD0(void *, unsigned char *);
int func_0016C020(void *);
int func_0016C040(void *);
int func_0016C070(void *);
void func_0016C0B0(void *);
int func_0016C180(float, void *);
int func_0016C470(float, void *);
int func_0016C4C0(void *, int);
void func_0016C620(void *);
void func_0016C7A0(int);
void func_0016C810(float, int, float *, float *, float *, short, int);
unsigned char *func_0016C980(int, int);
void func_0016C9B0(void *);
unsigned int func_0016CA00(unsigned char *);
float func_0016CA10(void *);
int func_0016CB20(void *);
void func_0016CB60(void *, int, int, int, int);
int func_0016CBD0(int);
int func_0016CC80(int);
int func_0016CCE0(int, int);
#endif

#ifndef SW2E_FILE_UNIT_STATES_C
void func_001CE800(unsigned char *);
void func_001CE9A0(unsigned char *);
void func_001CEA20(unsigned char *);
void func_001CEA40(unsigned char *);
void func_001CEA60(unsigned char *, unsigned char *);
int func_001CEB30(void);
void func_001CF000(unsigned char *, unsigned char *);
void func_001CF2A0(unsigned char *, unsigned char *, int);
void func_001CF3E0(unsigned char *, int);
#endif

#ifndef SW2E_FILE_UNIT_TOUCH_C
int func_00171FA8(int);
int func_00171FE0(void *, void *, unsigned char *);
int func_00172170(void *, void *, unsigned char *);
int func_00172280(void *, void *, unsigned char *);
float func_00172450(float);
#endif

#ifndef SW2E_FILE_UNLOCK_DATA_C
unsigned char *func_0039FAB0(int, int);
unsigned char *func_0039FB00(int);
unsigned char *func_0039FB40(int);
unsigned char *func_0039FB80(void);
unsigned char *func_0039FBB0(int);
void func_0039FCA0(int, int);
int func_0039FD80(int);
void func_0039FE00(int, int);
int func_0039FEE0(int);
void func_0039FF60(int, int);
int func_003A0040(int);
void func_003A00C0(int, int);
int func_003A01A0(int);
void func_003A0220(int, int);
int func_003A0280(int);
void func_003A02C0(int, int);
int func_003A02F0(int);
void func_003A0320(int, int, int);
int func_003A0380(int, int);
void func_003A03E0(int, int, int);
#ifndef SW2E_OWN_PROTO_func_003A0440
unsigned short func_003A0440(int, int);
#endif
void func_003A04A0(int, int, int);
int func_003A0500(int, int);
void func_003A0560(int, int);
int func_003A05B0(int);
void func_003A05F0(int, int);
unsigned int func_003A0630(int);
void func_003A0670(int, int);
unsigned int func_003A06B0(int);
void func_003A06F0(int, int);
unsigned int func_003A0730(int);
void func_003A0770(int, int);
unsigned int func_003A07B0(int);
void func_003A07F0(int, int);
unsigned int func_003A0830(int);
void func_003A0870(int, int);
unsigned int func_003A08B0(int);
void func_003A08F0(int, int);
unsigned int func_003A0930(int);
void func_003A0970(int, int);
unsigned int func_003A09B0(int);
void func_003A09F0(int, int);
unsigned int func_003A0A30(int);
void func_003A0A70(int, int);
#ifndef SW2E_OWN_PROTO_func_003A0AB0
unsigned char func_003A0AB0(int);
#endif
void func_003A0AF0(unsigned char *, int, int);
void func_003A0B20(int, int, int);
unsigned int func_003A0BA0(int, int);
void func_003A0C10(unsigned char *, int, int);
void func_003A0C50(int, int, int);
int func_003A0CB0(int, int);
void func_003A0D10(int, int);
unsigned int func_003A0D50(int);
void func_003A0D90(int, int);
unsigned int func_003A0DD0(int);
void func_003A0E10(int, int);
unsigned char func_003A0E50(int);
void func_003A0E90(int, int);
#ifndef SW2E_OWN_PROTO_func_003A0EC0
unsigned char func_003A0EC0(int);
#endif
void func_003A0EF0(int, int);
void func_003A0F30(int, int);
#ifndef SW2E_OWN_PROTO_func_003A0F60
unsigned char func_003A0F60(int);
#endif
void func_003A0F90(int, int, int);
unsigned char func_003A0FF0(int, int);
void func_003A1040(int, int, int);
#ifndef SW2E_OWN_PROTO_func_003A1070
unsigned char func_003A1070(int, int);
#endif
void func_003A10A0(int, int, int);
unsigned char func_003A1100(int, int);
void func_003A1150(int, int, int);
unsigned char func_003A1180(int, int);
void func_003A11B0(int, int);
unsigned char func_003A11F0(int);
void func_003A1230(int, int);
unsigned char func_003A1260(int);
void func_003A1290(int, int);
int func_003A12F0(int);
void func_003A1350(int, int);
#ifndef SW2E_OWN_PROTO_func_003A13B0
unsigned char func_003A13B0(int);
#endif
void func_003A1410(int, int);
int func_003A1510(int);
void func_003A15A0(int, int);
void func_003A16A0(int, int);
int func_003A17A0(int);
void func_003A1830(int, int);
int func_003A1930(int);
void func_003A19C0(int, int);
int func_003A1A20(int);
void func_003A1A60(int);
int func_003A1A80(void);
void func_003A1AA0(int);
int func_003A1AC0(void);
void func_003A1AE0(int);
int func_003A1B00(void);
void func_003A1B20(int);
int func_003A1B40(void);
void func_003A1B60(int, int);
int func_003A1C60(int);
void func_003A1CF0(int, int);
int func_003A1DF0(int);
void func_003A1E80(int, int);
void func_003A1F80(int, int);
unsigned int func_003A1FC0(int);
void func_003A2000(int, const unsigned char *);
unsigned char *func_003A2050(int);
void func_003A2090(int, int);
unsigned char func_003A20D0(int);
void func_003A2110(int, int);
unsigned char func_003A2150(int);
void func_003A2190(int, int);
unsigned char func_003A21D0(int);
unsigned char *func_003A2210(int);
void func_003A2230(int, unsigned int);
unsigned int func_003A2290(int);
void func_003A22E0(int, int);
unsigned char func_003A2320(int);
void func_003A2360(int, int);
unsigned char func_003A23A0(int);
void func_003A23E0(int, int, int);
unsigned char func_003A2450(int, int);
void func_003A24C0(int, int);
unsigned char func_003A2500(int);
void func_003A2540(int, int);
unsigned char func_003A2580(int);
void func_003A25C0(int, int);
unsigned char func_003A2600(int);
void func_003A2640(int, int, int);
int func_003A26E0(int, int);
void func_003A2750(int, int);
#ifndef SW2E_OWN_PROTO_func_003A27B0
unsigned char func_003A27B0(int);
#endif
void func_003A2810(int, int);
int func_003A28B0(int);
int func_003A2910(int, int);
void func_003A2940(int, int);
int func_003A2A00(void);
int func_003A2A60(void);
int func_003A2AC0(void);
void func_003A2B20(void);
void func_003A2D20(void);
void func_003A2ED0(void);
void func_003A3020(void);
void func_003A3260(void);
void func_003A3690(void);
void func_003A3710(void);
void func_003A3760(void);
void func_003A3920(int, int, int);
void func_003A3C10(void);
void func_003A3C70(void);
void func_003A3CE0(int);
void func_003A3DB0(void);
void func_003A3E30(void);
void func_003A3EB0(void);
void func_003A3EC0(int, int);
void func_003A47E0(int);
void func_003A4800(void);
void func_003A4830(void);
void func_003A4860(void);
void func_003A4890(void);
void func_003A4970(void);
void func_003A4980(void);
void func_003A4B00(void);
void func_003A4B40(void);
void func_003A4BA0(void);
void func_003A4D10(int);
void func_003A4D70(void);
void func_003A4E50(int);
void func_003A4F40(void);
void func_003A5290(int);
#endif

#ifndef SW2E_FILE_WAY_TESTS_C
int func_001EF900(unsigned char *, unsigned char *);
void func_001F0CD0(unsigned char *, unsigned char *);
void func_001F3150(int, int, int);
int func_001F3360(void *, unsigned char *);
int func_001F34F0(unsigned char *, unsigned char *, unsigned char *);
int func_001F3CF0(float *, float *);
void func_001F4280(unsigned char *, unsigned char *);
int func_001F45E0(float *, float *);
void func_001FC020(void);
void func_001FF760(float, unsigned char *);
void func_001FF8F0(unsigned char *, unsigned char *);
void func_001FFAC0(float, unsigned char *);
#endif

#ifndef SW2E_FILE_WEAPON_C
void func_0016CD30(void);
void func_0016CE80(void);
void func_0016CEB0(void);
unsigned char *func_0016CF30(int);
unsigned char *func_0016CF40(unsigned int);
int func_0016CFB0(int, void *);
int func_0016D060(int, void *, void *);
void func_0016D160(unsigned char *);
void func_0016D180(unsigned char *, const float *);
float func_0016D220(float, float, float, float, float *, const float *);
int func_0016D3F0(float, const float *, const float *, const float *);
int func_0016D580(const float *, const float *, const float *);
void func_0016E2E0(unsigned char *);
int func_0016E300(unsigned char *, int, unsigned char, int, int, int);
void func_0016E860(unsigned char *);
void func_0016E910(unsigned char *);
void func_0016EAB0(float, float *);
void func_0016EB20(float, float *);
void func_0016EB90(unsigned char *, void *, int);
void func_0016EBB0(unsigned char *, void *, int);
void func_0016EC90(float, float, unsigned char *, unsigned char *, unsigned char, int, int);
int func_0016F8E0(float, float *, int);
void func_001700A0(unsigned char *, unsigned int);
void func_001700F0(unsigned char *, int, float *, float *, int);
void func_00170300(unsigned char *, float *, float *, float *);
void func_00170510(unsigned char *, int, float *, float *);
void func_001706A0(unsigned char *, float *, float *);
int func_001707A0(int, int);
#endif

#ifndef SW2E_FILE_WINDOW_BOXES1_C
void func_00276B30(void);
void func_00276C80(void);
void func_00276DD0(void);
void func_002771E0(void);
void func_00277420(void);
void func_00277670(void);
void func_00277960(void);
void func_00277C60(void);
void func_00277E30(void);
void func_00277FB0(void);
void func_00278300(void);
#endif

#ifndef SW2E_FILE_WINDOW_BOXES2_C
void func_002857E0(int);
void func_002868F0(void);
void func_00286AC0(void);
void func_00288BB0(void);
void func_00289100(void);
void func_0028C330(int, int);
void func_0028D5D0(int);
#endif

#ifndef SW2E_FILE_WINDOW_BOXES3_C
void func_002ED190(int);
#endif

#ifndef SW2E_FILE_WRAPPERS_C
void func_001EABE0(unsigned char *, int, int);
void func_0021A610(unsigned char *);
void func_002582B0(void);
char *func_002A85D0(unsigned int);
void func_002D6FC0(void);
void func_002DB880(void);
void func_0038DC20(void);
void *func_0038F5C0(void);
int func_0038FDB0(void);
#endif


#endif
