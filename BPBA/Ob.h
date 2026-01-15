// Ob.h: interface for the COb class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OB_H__5F94BB6C_C6C7_4F01_8C18_65DAE70FC498__INCLUDED_)
#define AFX_OB_H__5F94BB6C_C6C7_4F01_8C18_65DAE70FC498__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "afx.h"
#include "Para.h"
#include "afxtempl.h"
class COb				//板卷类
{
public:
	void SetState(CString state);
	void SetDegrease(CString degrease);
	void SetPermitPass(int pass);
	void SetProcessLess(int less);
	void SetProductDate(CString date);
	bool MixMatch(COb POb);
	bool ThickMatch(COb POb);
	bool CurveMatch(COb POb);
	bool GetRest();
	void Is_Rest();
	void SetPRIR(int type);
	void SetLeave(bool bl);
	void SetMix(bool bl);
	BOOL IsLeave()const;
	BOOL IsMix()const;
	void SetNumber1(int num);
	void SetUrgenSign(int time);
	int TimeDif(CString strTime1, CString strTime2);
	void SetState(int state);
	void Setnum(int number);
	void SetSupplNum(CString SupplNum);
	void SetStuffGroup(CString StuffGroup);
	BOOL m_bIsMark;
	//void SetQuality(CString Quality);
	//void SetStatus(CString Status);
	void SetOrderNum(CString OrderNum);
	void SetOutmark(CString Outmark);
	void SetDegree(CString Degree);
	//void SetFinCoatBottom(CString FinCoatBottom);
	void SetDate(CString Date);
	void SetCoilNum(CString CoilNum);
	void SetCurve(CString Curve);
	void SetTrademark(CString Trademark);
//	void SetStuffGroup(CString StuffGroup);
//	void SetSupplNum(CString SupplNum);
	
	void SetWidth(int Width);
	void SetWeight(float Weight);
	void SetThick(float Thick);
	void SetStoveNum(int StoveNum);
	void SetOuter(int Outer);
	//void SetThickSign();
	COb();
	COb(int num,int height);
	virtual ~COb();
	int height;
	int number;   //便于查找半卷
	int number1;  // 算法连表中的半卷顺序
	int index;
	int num;
	CString m_strCoilNum;
	double m_nThick;
	double m_nWeight;
	int m_nWidth;
	int m_nLength;
	int collect_num;
	CString m_strCurve;
	CString m_strTrademark;
	CString m_strOutmark;
	CString m_strOrderNum;
	CString m_strDate;
	CString m_strDegree;
	CString DATA;
	int ingotlist[301];
	float weight_collect;

	int m_nstate;
	int m_nOuter;
	int m_nStoveNum;
	CString m_nStuffGroup;  //材料组别
	CString m_nSupplNum;    //补充号
    //float m_nThick;           //厚度
//	float m_nWeight;          //重量
	double PRI;                //钢卷优先级综合参数
	double PRINUM;             //在编排中钢卷优先级综合参数
//	int m_nWidth;             //宽度
	bool AdoptSign;           //钢卷是否采用标记
	void SetPRI(int type,int dream);            //设置钢卷优先级函数
	void SetThickSign();      //厚度标记函数
	bool ThickSign;           //厚度标记
	bool UrgenSign;           //交货期标记

	CString m_strProductDate;  //上工序生产时间
	int m_nProcessLess;        //工序欠量
	int m_nPermitPass;         //准发通过量
	CString m_strDegrease;     //是否已脱脂
	CString m_strstate;         //板卷状态，0-罩式炉，1-脱脂，2-轧机，3-酸洗
	double m_nOuterWg;

	bool m_isSign[6];
	int widthsign;
	bool Isused;
	bool IsYuliu;            //是否预留
	
//	int TimeDif(CString strTime1,CString strTime2);           //计算时间差函数
//	void SetUrgenSign(int time);
	COb & operator = (const COb &r_ob);
	COb(const COb *pOb);
private:
	bool m_isLeave;
	bool m_isMix;
	bool IsRest;
//	bool m_isSign[6];
};

#endif // !defined(AFX_OB_H__5F94BB6C_C6C7_4F01_8C18_65DAE70FC498__INCLUDED_)
