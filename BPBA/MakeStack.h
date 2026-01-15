// MakeStack.h: interface for the CMakeStack class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAKESTACK_H__A1A8E3FB_7E4B_4E78_88E8_D7359AEE9060__INCLUDED_)
#define AFX_MAKESTACK_H__A1A8E3FB_7E4B_4E78_88E8_D7359AEE9060__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Stack.h"
#include "Ob.h"
#include "Furnace.h"
#include <iostream>
#include "math.h"
#include "string.h"
#include "afxtempl.h"
#include "MyList.h"
#include <fstream>
#include "time.h"
#include "MyTS.h"
//#include "MainFrm.h"
class CMakeStack						//算法组垛类
{
public:
	float Heuristic(int *para, CMyList *coillist,CList<CStack,CStack> &ListS);
	bool CheckYuliu(CStack ts);
	void SelectOrder(CMyList *list,int loop,int num,int type);
	void MakeOrderSeclist1(CMyList *list, int num,CStack *tack,int type);
	void AssembleStove1(int *para,CMyList *coillist,CStack *tack,int nn);
	BOOL CheckWidth(CStack ts);
	void Yuliu(CMyList *list,CMyList *Beforelist);
	void AssembleEB(int *para,CMyList *coillist,CList <CStack,CStack> &ListS,int Short,int Long);
	void mainR(CList<COb,COb> &RList,CList<CStack,CStack> &StackList,COb *pob,int *para,sttc_para mypara);
	int DDQ(CStack *ts,int Long,int Short);
	void DelCoil(COb *pob);
	void SpecialOrder(CMyList *list,int num);
	void SpecialMatch(COb *pob,CStack *tack);
	CString Gettype(CStack *tack);
	void MakeOrderSeclist(CMyList *list,int num,CStack *tack);
	void MakeOrder(CMyList *list,COb *pob);
	void AssembleStove(int *para,CMyList *coillist,CStack *tack,int nn);
	void MakeOrder(COb *pob, int N);
	void SetPRINUM(CMyList *list);
	int * SetPara(int *para);
	void read_data(FILE *read_file,int N,COb *pc);
	CMakeStack();
	void mainS(CList<COb,COb> &list1,CList<COb,COb> &list2,CList<CStack,CStack> &stacklist1,COb *pob, int *parameter,int dream);
	float MakeStack(int *para,CMyList * coillist,CList <CStack,CStack> &ListS);
	virtual ~CMakeStack();
	CMyList *m_palgstacklist;
	CMyList *m_pseclist;
	COb *pob;
	int NHBnum;
	int NHSnum;
	int HHBnum;
	int HHSnum;
	int FulHnum; //需求时第一阶段HH个数
	float NHWeight; //需求时第一阶段NH重量
	int EBB;
	int EBS;
	bool deadline;
	CString DATA;
	int Long_NUM;
	CString YuliuNumCoil;
	int stage;  //需求时阶段标志
	CMyList *Remainlist;
	int less;
	

};

#endif // !defined(AFX_MAKESTACK_H__A1A8E3FB_7E4B_4E78_88E8_D7359AEE9060__INCLUDED_)
