// MyList.h: interface for the CMyList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MYLIST_H__0D6505D2_7765_4EA2_A3B0_AA8658FC3837__INCLUDED_)
#define AFX_MYLIST_H__0D6505D2_7765_4EA2_A3B0_AA8658FC3837__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "Ob.h"
#include "afx.h"
#include "afxtempl.h"

struct ObUnit
{
	COb *pOb;
	
    ObUnit* nextUnit;
};


class CMyList											//程序中用到的链表类
{
public:
	void InsertList(CMyList* OrieList,ObUnit* Position);
	void InsertList(CMyList* OrieList,int Position);
	void DeleteTail();
	COb* GetTail();
	COb* GetHead();
	void AddItem(COb Ob);
	int FindCoil(CString CoilNum,COb* pOb);
	void Move(int from,int to);
	void Del(int nIndex);
	COb* GetObject(int nIndex);
	ObUnit* GetHeadPtr();
	ObUnit* GetPtr(int nIndex=0);
	BOOL insert(int nIndex,COb *pOb);
	int GetTotal();
	CMyList();
	CMyList(COb* pOb);
	CMyList(const CMyList& r_MyList);
	virtual ~CMyList();
	void AddItem(COb* pOb);
	ObUnit *m_pHeadPtr,*m_pTailPtr;
	COb & operator [] (int nIndex);
	int state; //判断不合理数据时的状态变量

private:
	
	

};

#endif // !defined(AFX_MYLIST_H__0D6505D2_7765_4EA2_A3B0_AA8658FC3837__INCLUDED_)
