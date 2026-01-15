// MyList.cpp: implementation of the CMyList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "MyList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMyList::CMyList()
{
	m_pHeadPtr=NULL;
	m_pTailPtr=NULL;
    state=0;
}

CMyList::~CMyList()
{
	while(GetTotal()!=0)
	{
		Del(0);
	}
	
}

CMyList::CMyList(COb *pOb)
{
	m_pHeadPtr=new ObUnit;
	m_pTailPtr=m_pHeadPtr;
	m_pHeadPtr->pOb=pOb;
}
void CMyList::AddItem(COb *pOb)
{
	if(m_pHeadPtr==NULL)
	{	
		m_pHeadPtr=new ObUnit;
		m_pTailPtr=m_pHeadPtr;
		m_pHeadPtr->pOb=pOb;
		m_pHeadPtr->nextUnit=NULL;
		return;
	}
	ObUnit *temp=new ObUnit;
	m_pTailPtr->nextUnit=temp;
	m_pTailPtr=temp;
	m_pTailPtr->pOb=pOb;
	m_pTailPtr->nextUnit=NULL;
	return;
}


int CMyList::GetTotal()
{
	int i=0;
	if(this==NULL)
		return 0;
	ObUnit *t=m_pHeadPtr;
	while(t!=NULL)
	{
		t=t->nextUnit;
		i++;
	}
	return i;
}

BOOL CMyList::insert(int nIndex, COb *pOb)
{
	if(nIndex>GetTotal())
		return FALSE;
	if(nIndex==0)
	{
		ObUnit* tempUnit = m_pHeadPtr;
		m_pHeadPtr=new ObUnit;
		m_pHeadPtr->pOb=pOb;
		m_pHeadPtr->nextUnit=tempUnit;
		return TRUE;
	}
	if(nIndex==GetTotal())
	{
		AddItem(pOb);
		return TRUE;
	}
	ObUnit *t = GetPtr(nIndex-1);
	ObUnit *tempUnit = new ObUnit;
	tempUnit->pOb=pOb;
	tempUnit->nextUnit=t->nextUnit;
	t->nextUnit=tempUnit;
	return TRUE;

	

}


ObUnit* CMyList::GetPtr(int nIndex)
{
	int i =-1;

	ObUnit *t=m_pHeadPtr;
	while(t!=NULL)
	{
		i++;
		if(i==nIndex)
			return t;
		
		t=t->nextUnit;
		
	}
	return NULL;

}

ObUnit* CMyList::GetHeadPtr()
{
	return m_pHeadPtr;
}

COb* CMyList::GetObject(int nIndex)
{
	return GetPtr(nIndex)->pOb;
}

void CMyList::Del(int nIndex)
{
	if(GetTotal()==0)
		return;
	if(nIndex>(GetTotal()-1))
	{
//		AfxMessageBox("exception");
		return;
	}
	if((nIndex==0)&&(GetTotal()==1))
	{
//		delete m_pHeadPtr->pOb;
		delete m_pHeadPtr;
		m_pHeadPtr=NULL;
		m_pTailPtr=NULL;
		return;
	}
	
	if(nIndex==0)
	{
		ObUnit* temp=m_pHeadPtr;
		m_pHeadPtr = m_pHeadPtr->nextUnit;
//		delete temp->pOb;
		delete temp;
		return;
	}
	if (nIndex==(GetTotal()-1))
	{
		m_pTailPtr=GetPtr(nIndex-1);
		ObUnit *temp = GetPtr(nIndex-1);
		ObUnit *temp1 = temp->nextUnit;
	//	temp->nextUnit=temp1->nextUnit;
		temp->nextUnit = NULL ;
//		delete temp1->pOb;
		delete temp1;
		return;
	}
	ObUnit *temp = GetPtr(nIndex-1);
	ObUnit *temp1 = temp->nextUnit;
	temp->nextUnit=temp1->nextUnit;
//	delete temp1->pOb;
	delete temp1;
	return;
}

void CMyList::Move(int from, int to)
{
	if(GetTotal()==0)
		return;	
	if((from>GetTotal())&&(to>GetTotal()))
	{
//		AfxMessageBox("Ô½½ç");
		return;
	}
	if(from==to)
		return;
	COb *temp=new COb(GetPtr(from)->pOb);
	Del(from);
	insert(to,temp);

	
}

int CMyList::FindCoil(CString CoilNum,COb* pOb)
{
	int nIndex=-1;
	ObUnit *t=GetHeadPtr();
	while(t!=NULL)
	{
		nIndex++;
		if(t->pOb->m_strCoilNum==CoilNum)
		{
			if(pOb!=NULL)
				*pOb=*(t->pOb);
			return nIndex;
		}
		
		t=t->nextUnit;
	}
	return -1;
}

COb& CMyList::operator [] (int nIndex)
{
	return *(GetPtr(nIndex)->pOb);	
}

CMyList::CMyList(const CMyList& r_MyList)
{
	m_pHeadPtr=NULL;
	m_pTailPtr=NULL;
	if(r_MyList.m_pHeadPtr==NULL)
		return;
	ObUnit* pTemp=r_MyList.m_pHeadPtr;
	ObUnit* pTail=r_MyList.m_pTailPtr;
	COb* pOb;
	while(pTemp!=pTail)
	{
		pOb=new COb(pTemp->pOb);
		AddItem(pOb);
		pTemp=pTemp->nextUnit;
	}
	pOb=new COb(pTemp->pOb);
	AddItem(pOb);
	return;
}

void CMyList::AddItem(COb Ob)
{
	COb *pOb = new COb(Ob);
	AddItem(pOb);
}

COb* CMyList::GetHead()
{
	if(m_pHeadPtr!=NULL)
		return m_pHeadPtr->pOb;
	return NULL;
}

COb* CMyList::GetTail()
{
	if(m_pHeadPtr!=NULL)
		return m_pTailPtr->pOb;
	return NULL;
}

void CMyList::DeleteTail()
{
	Del(GetTotal()-1);
}

void CMyList::InsertList(CMyList *OrieList, int Position)
{
	if(Position==0)
	{
		if(this->GetTotal()==0)
		{
			m_pHeadPtr=OrieList->m_pHeadPtr;
			m_pTailPtr=OrieList->m_pTailPtr;
		}
	}
	else
	{
		if(GetPtr(Position)==m_pTailPtr)
		{
			m_pTailPtr->nextUnit=OrieList->m_pHeadPtr;
			m_pTailPtr=OrieList->m_pTailPtr;
		}
		else
		{
			ObUnit *pObUnit = GetPtr(Position);
			ObUnit *pNextUnit=pObUnit->nextUnit;
			pObUnit->nextUnit=OrieList->m_pHeadPtr;
			OrieList->m_pTailPtr=pNextUnit;
		}
	}

}

void CMyList::InsertList(CMyList *OrieList, ObUnit *Position)
{
	if((Position==m_pHeadPtr)&&(GetTotal()==0))
	{
		m_pHeadPtr=OrieList->m_pHeadPtr;
		m_pTailPtr=OrieList->m_pTailPtr;
	}
	else
	{
		if(Position==m_pTailPtr)
		{
			m_pTailPtr->nextUnit=OrieList->m_pHeadPtr;
			m_pTailPtr=OrieList->m_pTailPtr;
		}
		else
		{
			ObUnit *pNextUnit=Position->nextUnit;
			Position->nextUnit=OrieList->m_pHeadPtr;
			OrieList->m_pTailPtr->nextUnit=pNextUnit;
		}
	}
}




