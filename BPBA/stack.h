 // Stack.h: interface for the CStack class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_STACK_H__1922912B_A172_4E95_A856_6345220677E5__INCLUDED_)
#define AFX_STACK_H__1922912B_A172_4E95_A856_6345220677E5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "stdafx.h"
#include "afx.h"
#include "afxtempl.h"
#include "Ob.h"
#include "Furnace.h"
#include <iostream>
#include "math.h"
#include "string.h"
#define XN 4
                                                              
class CStack	//板卷垛的类
{
public:
	int CheckOutMark(CString Outmark,COb pob);
	void RemoveAll ();
	BOOL Testgrade(COb P);
	bool MixMatch(COb Coil,int type);
	bool Specmark(COb P,COb Q);
	BOOL CheckOurer();
	BOOL CheckHH();
	BOOL CheckNH();
	int GetUrgenNum();
	BOOL CheckUrgen();
	UINT m_nStoveNum;
	int SetStackNum();        //统计垛内板卷数函数
	int Coil_Num;             //垛内板卷数
	bool FixMatch(COb *pob);      //固定搭配函数
	void SetOrder();         //垛内排序函数
	float thickcost;         //厚度差异惩罚值
	int ordercost;           //合同差异惩罚值
	int difoucost;           //外径差异惩罚值
	int curvecost;           //退火曲线惩罚值
	int outercost;           //外径炉子搭配惩罚值
	int datecost;            //交货期惩罚值
	void iniSet();           //垛初始化函数
	float vZ(COb *pob);      //目标函数改变量函数
	bool ThickMatch(COb *pob,int sw);       //厚度匹配函数
	bool OuterMatch(COb *pob,int n);       //外径匹配函数
	CStack(const CStack& theSource);      
	double RestCapacity();   //剩余容量惩罚函数
	float ThickCost();       //厚度惩罚函数
	int DifOuCost();         //外径差异惩罚函数
	int OrderCost();         //合同差异函数
	bool CurveMatch(COb P,COb Q,int type,int k);         //退火曲线匹配函数
	int CurveCost();         //退火曲线惩罚函数
	int OuterCost();         //外径与炉子差异惩罚函数
	int DateCost();          //交货期惩罚函数
	int SumWidth();          //求垛总宽度函数
	int SWidth;              //垛总宽度
	float SWeight;           //垛总重量
	float SumWeight();       //求垛总重量函数
	void SetStUrSign();      //标记紧急标记函数
	bool StUrSign;           //炉子紧急标记
	COb coil[XN];            //钢卷
	CFurnace furnace;        //罩式炉  
	bool sym;                //该垛是否采用标记
	CString *mark;           //特殊出钢记号 
	float pri;
	bool thicksign;          //垛内有薄料的标志
	bool outersign;          //外径大于2050标志（用于标志大炉）
	CString Coilnum;         //聚类中心板卷号
	float MiniPri;
	CString DATA;
	BOOL isused;  //在交换过程中是否炉子被改变
	CString Swap_index;//记录交换的标号
	bool normal;        //需求计划中标志是否是满足产量的计划
	bool ismix;
	int nIndex;
	CStack();
	virtual ~CStack();
	CStack & operator =(const CStack &r_st);
};



#endif // !defined(AFX_STACK_H__1922912B_A172_4E95_A856_6345220677E5__INCLUDED_)
