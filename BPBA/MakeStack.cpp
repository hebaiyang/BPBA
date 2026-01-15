// MakeStack.cpp: implementation of the CMakeStack class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "BA.h"
#include "MakeStack.h"
#include "Ob.h"
#include "stack.h"
#include "MyList.h"
//#include "MyTS.h"
//#include "C4.h"
//#include "MainFrm.h"
//#include "ADOConn.h"
using namespace std;

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMakeStack::CMakeStack()
{
	m_palgstacklist=new CMyList;
	m_pseclist=new CMyList;
	NHBnum=0;
	 NHSnum=0;
	 HHBnum=0;
	 HHSnum=0;
	 EBB=0;
	 EBS=0;
	 deadline=false;
//	 DATA="20050508";
	 Long_NUM=0;
	 YuliuNumCoil="";
//	 CC4App *C4=(CC4App *)AfxGetApp();
}

CMakeStack::~CMakeStack()
{
	delete m_pseclist;
	delete m_palgstacklist;
}

void CMakeStack::read_data(FILE *read_file, int N, COb *pc)
{
	char buffer1[100];
	char buffer2[100];
	char buffer3[100];
	char buffer4[100];
	char buffer5[100];
	char buffer6[100];
	char buffer7[100];
	char buffer8[100];
	char buffer9[100];
	for(int i=0;i<N;i++)                                   //读取coilsi.text文件
	{
		fscanf(read_file,"%s %f %f %d %s   %s  %s  %s  %d  %s  %s  %s  %s",buffer1,&(pc[i].m_nThick),&(pc[i].m_nWeight),&(pc[i].m_nWidth),buffer2,buffer3,buffer4,buffer5,&(pc[i].m_nOuter),buffer6,buffer7,buffer8,buffer9);
		pc[i].m_strCoilNum=buffer1;
		pc[i].m_strCurve=buffer2;
		pc[i].m_strTrademark=buffer3;
		pc[i].m_strOutmark=buffer4;
		pc[i].m_strOrderNum=buffer5;
		pc[i].m_nStuffGroup=buffer6;
		pc[i].m_nSupplNum=buffer7;
		pc[i].m_strDate=buffer8;
		pc[i].m_strDegree=buffer9;
		pc[i].index=i+1;
		pc[i].number=i;
	}
	fclose(read_file);
}


int * CMakeStack::SetPara(int *para)
{
	cout<<"请输入要编排的板卷数量:"<<endl;
	scanf("%d",&para[0]);          //总的钢卷数量
	cout<<"NH大炉数量:"<<endl;
	scanf("%d",&para[1]);          //NH大炉数量
	cout<<"NH小炉数量:"<<endl;
	scanf("%d",&para[2]);          //NH小炉数量
	cout<<"HH大炉数量:"<<endl;
	scanf("%d",&para[3]);          //HH大炉数量
	cout<<"HH小炉数量:"<<endl;
	scanf("%d",&para[4]);          //HH小炉数量
	return(para);

}

void CMakeStack::SetPRINUM(CMyList *list)
{
	for(int i=0;i<list->GetTotal();i++)
	{
		COb* pCoil = list->GetObject(i);
		pCoil->PRINUM=0;
		if(pCoil->UrgenSign)                    //交货期优先
		    pCoil->PRINUM+=10;//2
	    if((pCoil->m_nStuffGroup=="25")||(pCoil->m_nStuffGroup=="2C"))            //材料组别优先
		    pCoil->PRINUM+=1.5;
	    if(pCoil->m_strDegree=="4")                 //分选度优先
		    pCoil->PRINUM+=1.5; 
	    if((pCoil->m_strCurve=="11")||              //退火曲线优先
		   (pCoil->m_strCurve=="12")||
		   (pCoil->m_strCurve=="13")||
		   (pCoil->m_strCurve=="33")||
		   (pCoil->m_strCurve=="34")||
		   (pCoil->m_strCurve=="66")||
		   (pCoil->m_strCurve=="67")||
		   (pCoil->m_strCurve=="68"))
		    pCoil->PRINUM+=0.5;
		if(pCoil->m_nWidth<1100)
		{
			if(pCoil->m_nWeight>30)
			{
				pCoil->PRINUM+=1.4;//1.4
			}
			pCoil->PRINUM+=1;
			pCoil->widthsign=1;
		}	    
		else if(pCoil->m_nWidth>1500)
		{
			if(pCoil->m_nWeight>30)
			{
			    pCoil->PRINUM+=1.3;//1.3
			}
			pCoil->PRINUM+=0.9;
			pCoil->widthsign=2;
		}
		else if(pCoil->m_nWidth<1200)
		{
			if(pCoil->m_nWeight>30)
			{
			    pCoil->PRINUM+=1.1;//1.1
			}
			pCoil->PRINUM+=0.8;
			pCoil->widthsign=1;
		}
		else if(pCoil->m_nWidth>1400)
		{
			if(pCoil->m_nWeight>30)
			{
			    pCoil->PRINUM+=1;//1
			}
			pCoil->PRINUM+=0.7;
			pCoil->widthsign=2; 
		}
		else
		{
			if(pCoil->m_nWeight>30)
			{
				pCoil->PRINUM+=0.5;
			}
            pCoil->widthsign=0;
		}
		if(pCoil->m_nThick<1.0)
			pCoil->PRINUM+=2;
	}

}

void CMakeStack::mainS(CList<COb,COb> &list1,CList<COb,COb> &list2,CList<CStack,CStack> &stacklist1,COb *pob, int *parameter,int dream)
{
	Para C4;
	DATA=C4.DATA[dream];
	clock_t starttime,endtime;
	starttime=clock();
//	CMainFrame* pMf = (CMainFrame*)AfxGetMainWnd();
//	CC4Doc *pDoc=(CC4Doc*)pMf->GetActiveDocument();
	FILE *file,*fp;
	CMyList *coillist;                        //原始钢卷链表
	coillist=new CMyList;
    CStack ts;
	int BNHnum=0;                             //用于标记炉子号
	int SNHnum=0;
	int BHHnum=0;
	int SHHnum=0;
	int EBnerB=0;
	int EBnerS=0;
	float TotalW=0;//装炉总重量
	COb pp[300];

	for(int i=1;i<=parameter[0];i++)           
	{
		pp[i]=pob[i];

	}
	for(int i=1;i<=parameter[0];i++)           
	{
		//对钢卷进行厚度标记：
		pp[i].SetThickSign();
		//对钢卷进行紧急标记：
/*		if(pob[i].m_strCoilNum=="124147800")
			int a=0;*/
		pp[i].SetUrgenSign(pob[i].TimeDif(pp[i].m_strDate,DATA));
//		pob[i].SetPRI(1);
		//产生钢卷优先级：
//         if(pDoc->isPRI==1)
// 		    pob[i].SetPRI(1);
// 		else
// 			pob[i].SetPRI(2);
		
	}
//	pMf->prodlg->m_prgrss.SetPos(300);
	MakeOrder(pp,parameter[0]);              //按优先级和重量排序

	 for(int i=1;i<=parameter[0];i++)              //产生钢卷原始数据链表
	 {
		 pp[i].height=i;
		// COb* pOb1=new COb(&pp[i]);
		//coillist->AddItem(pOb1);
		 coillist->AddItem(&pp[i]);
	 }
//	 Yuliu(coillist,Beforelist);
    FILE *fp2;
    if((fp2=fopen("coil_order.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	for(int m=0;m<coillist->GetTotal();m++)
	{
		COb* pCoil=coillist->GetObject(m);
		fprintf(fp2,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",pCoil->index,pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree,pCoil->PRI);
	}
	fclose(fp2);


	FILE *fp1;
if((fp1=fopen("my.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	 float recorde=0;       //如果达到所需要的炉子数或是没有再可以排的炉子的时候就不再循环
	 less=0;
	 TotalW=MakeStack(parameter,coillist,stacklist1);
	 less++;
     for(int i=0;i<10;i++)
	 {
		 if(NHBnum==parameter[1]&&HHBnum==parameter[3]&&NHSnum==parameter[2]&&HHSnum==parameter[4])
			 break;
		 recorde=TotalW;
		 TotalW+=MakeStack(parameter,coillist,stacklist1);
		 if(TotalW-recorde<0.0001||(NHBnum==parameter[1]&&HHBnum==parameter[3]&&NHSnum==parameter[2]&&HHSnum==parameter[4]))
			 break;
	 }
	 fprintf(fp1,"%f",(float)(clock()-starttime)/1000);
	 fclose(fp1);

	 /**********************************加入交换****************************************/
	 bool a=false;
	 bool b=false;
	 bool d=false;
	 bool c=false;
	 bool f=false;
	 int w=0;
	 int e=0;
//	 cout<<"total weight:"<<TotalW<<endl;
	 for(int i=0;i<stacklist1.GetCount();i++)
	 {
		 ts=stacklist1.GetAt(stacklist1.FindIndex(i));
		 for(int k=0;k<XN;k++)
		 {
			 if(ts.coil[k].m_nOuter!=0&&ts.coil[k].m_strCoilNum!=ts.Coilnum&&ts.coil[k].m_nstate!=1&&ts.furnace.Fur_type!="EBB"&&ts.furnace.Fur_type!="EBS")
			 {
				 for(int m=0;m<coillist->GetTotal();m++)
				 {
					 COb *pCoil=coillist->GetObject(m);
					 if((pCoil->m_nOuter>=2050&&ts.coil[k].m_nOuter<2050)||(pCoil->m_nOuter<2050&&ts.coil[k].m_nOuter>=2050))
						 continue;
					 
					 //if(ts.outersign==false&&pCoil->m_nOuter>=2050)
						// continue;
					 a=ts.CurveMatch(ts.coil[0],*pCoil,2,k);
					 e=ts.SumWidth()+pCoil->m_nWidth-ts.coil[k].m_nWidth;
				     w=TotalW+pCoil->m_nWeight-ts.coil[k].m_nWeight;
				     b=ts.ThickMatch(pCoil,k);
				     d=ts.OuterMatch(pCoil,k);
					 c=true;
					 f=true;
					 if(ts.furnace.Fur_type=="NH"&&atoi(pCoil->m_strCurve)>60)
						 c=false;
					 if(a&&b&&d&&pCoil->m_nWidth<=ts.coil[k].m_nWidth&&c&&f&&(pCoil->m_nWeight+pCoil->PRI>=ts.coil[k].m_nWeight+ts.coil[k].PRI)&&!pCoil->IsLeave())
					 {
						 COb *pob=&(pp[stacklist1.GetAt(stacklist1.FindIndex(i)).coil[k].height]);//new COb
						 ts.coil[k]=*pCoil;
						 stacklist1.SetAt(stacklist1.FindIndex(i),ts);
						 coillist->Del(m);
						 coillist->AddItem(pob);
						 TotalW=w;
					 }
				 }
			 }
		 }
		 stacklist1.GetAt(stacklist1.FindIndex(i)).SetOrder();
	 }
     /**********************************交换结束***************************************/
// 	 for(i=0;i<coillist->GetTotal();i++)
// 	 {
// 		 coillist->GetObject(i)->num=i;
// 	 }
// 	 TotalW+=MakeStack(parameter,coillist,stacklist1);
	 if((fp=fopen("Cresult.txt","wt+"))==NULL) 
	 {
		printf("Cannot open file strike any key exit!");
		exit(1);
	 }
	 float ww = 0;
	 float wh=0;
	 for(int i=0;i<stacklist1.GetCount();i++)
	 {  
		//垛与炉子搭配
 		ts=stacklist1.GetAt(stacklist1.FindIndex(i));
		ts.SetOrder();
		//ts.furnace.Fur_type;
		if(ts.furnace.Fur_type=="NH"&&ts.outersign==false&&ts.SumWeight()<99&&SNHnum<parameter[2])
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 3001+SNHnum;
					ts.m_nStoveNum=3001+SNHnum;
					ts.furnace.Fur_type="NHS";
					fprintf(fp,"%d	%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].index,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
				}
			}
			fprintf(fp,"\n");
			float sumweight;
			sumweight=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWeight();
		    float sumwidth;
			sumwidth=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWidth();
			stacklist1.SetAt(stacklist1.FindIndex(i),ts);
			SNHnum++;
		}
		else if(ts.furnace.Fur_type=="NH"&&BNHnum<parameter[1])
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 1001+BNHnum;
					ts.m_nStoveNum=1001+BNHnum;
					ts.furnace.Fur_type="NHB";
					fprintf(fp,"%d	%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].index,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
				}
			}
			fprintf(fp,"\n");
			float sumweight;
			sumweight=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWeight();
			float sumwidth;
			sumwidth=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWidth();
			stacklist1.SetAt(stacklist1.FindIndex(i),ts);
			BNHnum++;
		}
		else if(ts.furnace.Fur_type=="HH"&&ts.outersign==false&&ts.SumWeight()<99&&SHHnum<parameter[4])
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 4001+SHHnum;
					ts.m_nStoveNum=4001+SHHnum;
					ts.furnace.Fur_type="HHS";
					fprintf(fp,"%d	%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].index,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
				}
			}
			fprintf(fp,"\n");
			float sumweight;
			sumweight=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWeight();
			float sumwidth;
			sumwidth=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWidth();
			stacklist1.SetAt(stacklist1.FindIndex(i),ts);
			SHHnum++;
		}
		else if(ts.furnace.Fur_type=="HH"&&BHHnum<parameter[3])
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 2001+BHHnum;
					ts.m_nStoveNum=2001+BHHnum;
					ts.furnace.Fur_type="HHB";
					fprintf(fp,"%d	%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].index,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
				}
			}
			fprintf(fp,"\n");
			float sumweight;
			sumweight=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWeight();
			float sumwidth;
			sumwidth=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWidth();
			stacklist1.SetAt(stacklist1.FindIndex(i),ts);
			BHHnum++;
		}
		else if(ts.furnace.Fur_type=="EBB"&&EBnerB<parameter[6])
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 5001+EBnerB;
					ts.m_nStoveNum=5001+EBnerB;
					ts.furnace.Fur_type="EBB";
					fprintf(fp,"%d	%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].index,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
				}
			}
			fprintf(fp,"\n");
			float sumweight;
			sumweight=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWeight();
			float sumwidth;
			sumwidth=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWidth();
			stacklist1.SetAt(stacklist1.FindIndex(i),ts);
			EBnerB++;
		}
		else if(ts.furnace.Fur_type=="EBS"&&EBnerS<parameter[7])
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 6001+EBnerS;
					ts.m_nStoveNum=6001+EBnerS;
					ts.furnace.Fur_type="EBS";
					fprintf(fp,"%d	%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].index,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
				}
			}
			fprintf(fp,"\n");
			float sumweight;
			sumweight=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWeight();
			float sumwidth;
			sumwidth=stacklist1.GetAt(stacklist1.FindIndex(i)).SumWidth();
			stacklist1.SetAt(stacklist1.FindIndex(i),ts);
			EBnerS++;
		}
	 }
	 for(int i=0;i<stacklist1.GetCount();i++)
	{
		    for(int j=0;j<XN;j++)
			{         
			    if(stacklist1.GetAt(stacklist1.FindIndex(i)).coil[j].m_nOuter!=0)
				{      //产生使用钢卷链表
				    list1.AddTail(stacklist1.GetAt(stacklist1.FindIndex(i)).coil[j]);
				}
			}
		    stacklist1.GetAt(stacklist1.FindIndex(i)).SumWeight();   //求垛重
		    stacklist1.GetAt(stacklist1.FindIndex(i)).SumWidth();
	        ww+=stacklist1.GetAt(stacklist1.FindIndex(i)).SWeight;   //求总重
			wh+=stacklist1.GetAt(stacklist1.FindIndex(i)).SWidth;   //求总重
		
	}
	for(int k=1;k<=parameter[0];k++)
	{
		BOOL aa;
		aa=FALSE;
        for(int i=0;i<stacklist1.GetCount();i++)
		{
			for(int j=0;j<XN;j++)
			{         
			    if(stacklist1.GetAt(stacklist1.FindIndex(i)).coil[j].m_nOuter!=0)
				{      //产生使用钢卷链表
				    //list1.AddTail(stacklist1.GetAt(stacklist1.FindIndex(i)).coil[j]);
				
					CString aaa1=stacklist1.GetAt(stacklist1.FindIndex(i)).furnace.Fur_type;
					if(pob[k].m_strCoilNum==stacklist1.GetAt(stacklist1.FindIndex(i)).coil[j].m_strCoilNum)
					{
						if(stacklist1.GetAt(stacklist1.FindIndex(i)).coil[j].IsLeave()==true)
							pob[k].SetLeave(true);
						aa=TRUE;
						break;
					}
				}
			}
			if(aa)
				break;
		}
		if(!aa)
		{
			int index=0;
			int Len=YuliuNumCoil.GetLength();
			CString str;
			while(index+9<=Len)
			{
				str=YuliuNumCoil.Mid(index,9);
				if(str==pob[k].m_strCoilNum)
				{
					pob[k].SetLeave(true);
					pob[k].IsYuliu=true;
					break;
				}
				index+=9;
			}
			fprintf(fp,"\n%d",pob[k].index);
             list2.AddTail(pob[k]);
		}
	}
	fclose(fp);
	float averageweight;
//	int averagewidth;
//    averageweight=(ww/(parameter[1]+parameter[2]+parameter[3]+parameter[4]));
	averageweight=(ww/(NHBnum+NHSnum+HHBnum+HHSnum));   /////my
	//end-start;
	//printf("The time was:%ld\n",end-start);
//	delete []pob;
//	if(coillist)
//		delete coillist;
	while(coillist->GetTotal()!=0)
	{
//		delete coillist->GetObject(coillist->GetTotal()-1);
		coillist->Del(coillist->GetTotal()-1);
	}
	delete coillist;
	//CMyTS TS;
	//TS.MainT(pob,list1,list2,stacklist1,parameter,starttime,dream,fp);

}

void CMakeStack::MakeOrder(COb *pob, int N)/*----------按优先级和重量排序----------*/
{
		COb CC;
	int i,j,k;
	for(j=1;j<=N;j++)
	{
		k=j;
		for(i=j;i<=N;i++)
		{
			if((pob[i].PRI>pob[j].PRI)||(pob[i].PRI==pob[j].PRI&&pob[i].m_nWeight>pob[j].m_nWeight))
			{
				k=i;
				CC=pob[k];
				pob[k]=pob[j];
				pob[j]=CC;
			}
		}
	}
/*	for(j=0;j<N;j++)
	{
		k=j;
		for(i=j;i<N;i++)
		{
			if(pob[i].PRI==pob[j].PRI)
			{
				if(pob[i].m_nWeight>pob[j].m_nWeight)
				{
					k=i;
					CC=pob[k];
					pob[k]=pob[j];
					pob[j]=CC;
				}
			}
		}		
	}*/

}

float CMakeStack::MakeStack(int *para,CMyList *coillist,CList <CStack,CStack> &ListS)
{
//	CMainFrame* pMf = (CMainFrame*)AfxGetMainWnd();
//	CC4Doc *pDoc=(CC4Doc*)pMf->GetActiveDocument();
	float total=0;
	CStack *tstack;
	int counter=0;  //计数器
	int Long=50*(para[1]+para[2]+para[3]+para[4])/100;    //para[5]:DDQ比
	int Short=(para[1]+para[2]+para[3]+para[4])-Long;
//	AssembleEB(para,coillist,ListS,Short,Long);
	bool flag;
	int HHNeedToMove=0;   //由于优先级大需要被换出的个数
	int k;
	for(int m=0;m<coillist->GetTotal();m++)
	{
		coillist->GetObject(m)->num=m;
	}
	for(int k=0;k<coillist->GetTotal();k++)
	{
		tstack=new CStack;
		AssembleStove(para,coillist,tstack,counter);
		flag=false;
		bool urgenflag=true&&(1==2);
		int num=0;
		for(int i=0;i<XN;i++)
		{
			if(tstack->coil[i].m_nOuter!=0)
			{
				if(tstack->coil[i].PRI==21)
					num++;
			}
		}
		urgenflag=urgenflag&&(num>=1);	
		if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(urgenflag&&tstack->SumWidth()>=3800)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||(tstack->SumWidth()>3600&&tstack->thicksign==true))&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false&&tstack->SumWeight()<99&&CheckWidth(*tstack))
		{
			if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
			{
				flag=true;
				tstack->SetOrder();
			    tstack->furnace.Fur_type="NH";
			    ListS.AddTail(*tstack);
			    total+=tstack->SumWeight();
			    NHSnum++;
//				counter=0;
                for(int i=0;i<XN;i++)
				{
				    if(tstack->coil[i].m_nOuter!=0)
					{
				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					    coillist->Del(nIndex);
					}
				}
				if(DDQ(tstack,Long,Short)==1)
					Long_NUM++;
			}
			
		}
		else if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(urgenflag&&tstack->SumWidth()>=3800)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||(tstack->SumWidth()>3600&&tstack->thicksign==true&&CheckWidth(*tstack)))&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false&&tstack->SumWeight()<99&&CheckWidth(*tstack))
		{
			if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
			{
				flag=true;
				tstack->SetOrder();
			    tstack->furnace.Fur_type="HH";
			    ListS.AddTail(*tstack);
				if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					HHNeedToMove++;
			    total+=tstack->SumWeight();
			    HHSnum++;
//				counter=0;
                for(int i=0;i<XN;i++)
				{
				    if(tstack->coil[i].m_nOuter!=0)
					{
				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					    coillist->Del(nIndex);
					}
				}
				if(DDQ(tstack,Long,Short)==1)
					Long_NUM++;
			}
		}
		else if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(urgenflag&&tstack->SumWidth()>=3800)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||tstack->SumWeight()>110||(tstack->thicksign==true&&tstack->SumWidth()>3600))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1]&&CheckWidth(*tstack))
		{
			if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
			{
				flag=true;
				tstack->SetOrder();
			    tstack->furnace.Fur_type="NH";
			    ListS.AddTail(*tstack);
			    total+=tstack->SumWeight();
			    NHBnum++;
//				counter=0;
                for(int i=0;i<XN;i++)
				{
				    if(tstack->coil[i].m_nOuter!=0)
					{
				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					    coillist->Del(nIndex);
					}
				}
				if(DDQ(tstack,Long,Short)==1)
					Long_NUM++;
			}
		}
		else if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(urgenflag&&tstack->SumWidth()>=3800)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||tstack->SumWeight()>110||(tstack->thicksign==true&&tstack->SumWidth()>3600))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3]&&CheckWidth(*tstack))
		{
			if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
			{
				flag=true;
				tstack->SetOrder();
			    tstack->furnace.Fur_type="HH";
			    ListS.AddTail(*tstack);
			    total+=tstack->SumWeight();
				if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					HHNeedToMove++;
			    HHBnum++;
//				counter=0;
                for(int i=0;i<XN;i++)
				{
				    if(tstack->coil[i].m_nOuter!=0)
					{
				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					    coillist->Del(nIndex);
					}
				}
				if(DDQ(tstack,Long,Short)==1)
					Long_NUM++;
			}
		}
		else
			counter++;
		delete tstack;
//		m_palgstacklist=new CMyList;
		if(flag==true)
		{
            for(int i=0;i<coillist->GetTotal();i++)
			{
			    coillist->GetObject(i)->num=i;
			}
		}
		
	}
	if(NHBnum<para[1]||HHBnum<para[3])
	{
		counter=0;
		for(k=0;k<coillist->GetTotal();k++)
		{
			tstack=new CStack;
		    AssembleStove(para,coillist,tstack,counter);
			flag=false;
			if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||(tstack->SumWidth()>3600&&tstack->thicksign==true)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false&&tstack->SumWeight()<99&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||(tstack->SumWidth()>3600&&tstack->thicksign==true)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false&&tstack->SumWeight()<99&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||tstack->SumWeight()>105||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].PRI<=10&&tstack->Coil_Num>2)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=80)||(tstack->coil[0].PRI<=20&&tstack->SumWeight()>=90)||tstack->SumWeight()>105||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else
				counter++;
		    delete tstack;
//		    m_palgstacklist=new CMyList;
			if (flag==true)
			{
				for(int i=0;i<coillist->GetTotal();i++)
				{
			        coillist->GetObject(i)->num=i;
				}
			}
			
		}
	}
	if(NHBnum<para[1]||HHBnum<para[3])
	{
		counter=0;
		for(k=0;k<coillist->GetTotal();k++)
		{
			tstack=new CStack;
		    AssembleStove(para,coillist,tstack,counter);
			flag=false;
			if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||(tstack->SumWidth()>3600&&tstack->thicksign==true)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false&&tstack->SumWeight()<99&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||(tstack->SumWidth()>3600&&tstack->thicksign==true)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false&&tstack->SumWeight()<99&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>99||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>99||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else
				counter++;
		    delete tstack;
//		    m_palgstacklist=new CMyList;
			if (flag==true)
			{
				for(int i=0;i<coillist->GetTotal();i++)
				{
			        coillist->GetObject(i)->num=i;
				}
			}
			
		}
	}
    if(NHBnum<para[1]||HHBnum<para[3]||NHSnum<para[2]||HHSnum<para[4])
	{
		counter=0;
		for(k=0;k<coillist->GetTotal();k++)
		{
			tstack=new CStack;
		    AssembleStove(para,coillist,tstack,counter);
			flag=false;
			if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>95||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
				if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>95||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
				if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>95||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>95||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else
				counter++;
			
		    delete tstack;
//		    m_palgstacklist=new CMyList;
			if (flag==true)
			{
				for(int i=0;i<coillist->GetTotal();i++)
				{
			        coillist->GetObject(i)->num=i;
				}
			}
			
		}
	}
	if(NHBnum<para[1]||HHBnum<para[3]||NHSnum<para[2]||HHSnum<para[4])
	{
		counter=0;
		for(k=0;k<coillist->GetTotal();k++)
		{
			tstack=new CStack;
		    AssembleStove(para,coillist,tstack,counter);
			flag=false;
			if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>90||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
				if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>90||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
				if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>90||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||tstack->SumWeight()>90||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3]&&CheckWidth(*tstack))
			{
			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else
				counter++;
		    delete tstack;
//		    m_palgstacklist=new CMyList;
			if (flag==true)
			{
				for(int i=0;i<coillist->GetTotal();i++)
				{
			        coillist->GetObject(i)->num=i;
				}
			}
			
		}
	}
	if(NHBnum<para[1]||HHBnum<para[3]||NHSnum<para[2]||HHSnum<para[4])
	{
		counter=0;
		for(k=0;k<coillist->GetTotal();k++)
		{
			tstack=new CStack;
		    AssembleStove(para,coillist,tstack,counter);
			flag=false;
			if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>1)||tstack->SumWeight()>20||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
// 				if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>1)||tstack->SumWeight()>20||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550&&tstack->SumWeight()<99))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
// 				if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>1)||tstack->SumWeight()>20||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1]&&CheckWidth(*tstack))
			{
// 			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>1)||tstack->SumWeight()>20||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3]&&CheckWidth(*tstack))
			{
// 			    if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else
				counter++;
		    delete tstack;
//		    m_palgstacklist=new CMyList;
			if (flag==true)
			{
				for(int i=0;i<coillist->GetTotal();i++)
				{
			        coillist->GetObject(i)->num=i;
				}
			}
			
		}
	}
	if(NHBnum<para[1]||HHBnum<para[3]||NHSnum<para[2]||HHSnum<para[4])
	{
		counter=0;
		deadline=true;
		for(k=0;k<coillist->GetTotal();k++)
		{
			tstack=new CStack;
		    AssembleStove(para,coillist,tstack,counter);
			flag=false;
			if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||(tstack->Coil_Num>=1)||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false)
			{
				flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
			}
			else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||(tstack->Coil_Num>=1)||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false)
			{
				flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||(tstack->Coil_Num>=1)||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1])
			{
				flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
			}
		    else if(((tstack->coil[0].m_nstate==1&&tstack->Coil_Num>2)||(tstack->Coil_Num>=1)||(tstack->thicksign==true&&tstack->SumWidth()>3600)||(tstack->SumWidth()>4550))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3])
			{
				flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
			}
			else
				counter++;
		    delete tstack;
//		    m_palgstacklist=new CMyList;
			if (flag==true)
			{
				for(int i=0;i<coillist->GetTotal();i++)
				{
			        coillist->GetObject(i)->num=i;
				}
			}
			
		}
	}//结束位置
	while(NHBnum+NHSnum<para[1]+para[2]||HHBnum+HHSnum<para[3]+para[4])
	{
		flag=false;
		counter=0;
//		deadline=true;
		for(int k=0;k<coillist->GetTotal();k++)
		{
			if(k==59)
				int a=0;
			tstack=new CStack;
		    AssembleStove(para,coillist,tstack,counter);
			flag=false;
			if((tstack->SumWidth()>4550||tstack->SumWeight()>=70||(less>0&&tstack->Coil_Num>=2))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="NH"&&NHSnum<para[2]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
				if(DDQ(tstack,Long,Short)==1||DDQ(tstack,Long,Short)==2)
				{
					flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
				}
			}
			else if((tstack->SumWidth()>4550||tstack->SumWeight()>=70||(less>0&&tstack->Coil_Num>=2))&&tstack->SumWeight()<99&&tstack->furnace.Fur_type=="HH"&&HHSnum<para[4]&&tstack->outersign==false&&CheckWidth(*tstack))
			{
				flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHSnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
			}
		    else if((tstack->SumWidth()>4550||tstack->SumWeight()>=70||(less>0&&tstack->Coil_Num>=2))&&tstack->furnace.Fur_type=="NH"&&NHBnum<para[1]&&CheckWidth(*tstack))
			{
				flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="NH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
			        NHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
			}
		    else if((tstack->SumWidth()>4550||tstack->SumWeight()>=70||(less>0&&tstack->Coil_Num>=2))&&tstack->furnace.Fur_type=="HH"&&HHBnum<para[3]&&CheckWidth(*tstack))
			{
				flag=true;
				    tstack->SetOrder();
			        tstack->furnace.Fur_type="HH";
			        ListS.AddTail(*tstack);
			        total+=tstack->SumWeight();
					if(tstack->MiniPri>44)          //全氢炉如果优先级最小的板卷大于44则需要被换出
					    HHNeedToMove++;
			        HHBnum++;
//					counter=0;
                    for(int i=0;i<XN;i++)
					{
				        if(tstack->coil[i].m_nOuter!=0)
						{
				            int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
					        coillist->Del(nIndex);
						}
					}
				    if(DDQ(tstack,Long,Short)==1)
					    Long_NUM++;
			}
			else
				counter++;
		    delete tstack;
//		    m_palgstacklist=new CMyList;
			if (flag==true)
			{
				for(int i=0;i<coillist->GetTotal();i++)
				{
			    coillist->GetObject(i)->num=i;
				}
			}
			
		}
		if(flag==false)
			break;
	}
// 	if(HHSnum<para[4]||HHBnum<para[3]||HHNeedToMove>0) //9.21
// 	{
// 		int k=0;
// 		int coilnum=1;
// 		int HHcheck=1;
// 		bool adopt;
// 		while((HHSnum<para[4]&&HHBnum<para[3]&&HHNeedToMove>0)||k<coillist->GetTotal())
// 		{
// 			tstack=new CStack;
// 			adopt=false;
// 			
// 			COb *pcoil=coillist->GetObject(k);
// 			CString a=pcoil->m_strOutmark.Mid(0,5);
// 			if(atoi(pcoil->m_strCurve)==65&&pcoil->m_nThick<1.1&&(pcoil->m_strOutmark.Mid(0,6)=="DT0145"||pcoil->m_strOutmark.Mid(0,6)=="DT0144"||pcoil->m_strOutmark.Mid(0,6)=="DT0138"||pcoil->m_strOutmark.Mid(0,6)=="DT0148"||pcoil->m_strOutmark.Mid(0,6)=="AP0740"))
// 			{
// 				tstack->coil[0]=pcoil;
// 				tstack->MiniPri=tstack->coil[0].PRI;
// 				for(int i=0;i<coillist->GetTotal();i++)
// 				{
// 					COb *pcoil1=coillist->GetObject(i);
// 					if(pcoil1->m_strCoilNum!=pcoil->m_strCoilNum&&((atoi(pcoil1->m_strCurve)==65&&pcoil->m_nThick<1.1&&(pcoil->m_strOutmark.Mid(0,6)=="DT0145"||pcoil->m_strOutmark.Mid(0,6)=="DT0144"||pcoil->m_strOutmark.Mid(0,6)=="DT0138"||pcoil->m_strOutmark.Mid(0,6)=="DT0148"||pcoil->m_strOutmark.Mid(0,6)=="AP0740"))
// 						||((atoi(pcoil1->m_strCurve)==1||atoi(pcoil1->m_strCurve)==2)&&pcoil1->m_nThick>=1.2&&pcoil1->m_strOrderNum.Mid(1,1)>="0"&&pcoil1->m_strOrderNum.Mid(1,1)<="9"&&(pcoil1->m_strOutmark.Mid(0,6)=="AP0740"||pcoil1->m_strOutmark.Mid(0,6)=="AP1056"))))
// 					{
// 						pcoil1->AdoptSign=false;
// 						m_palgstacklist->AddItem(pcoil1);
// 					}
// 				}
// 				int loop=m_palgstacklist->GetTotal();
// 				for(int outer=0;outer<loop;outer++)
// 				{
// 					COb *outcoil=m_palgstacklist->GetObject(outer);
// 					if(!outcoil->AdoptSign)
// 					{
// 						tstack->coil[coilnum++]=outcoil;
// 						if(atoi(outcoil->m_strCurve)>50)
// 							HHcheck++;
// 						if(outcoil->PRI<tstack->MiniPri)
// 							tstack->MiniPri=outcoil->PRI;
// 						outcoil->AdoptSign=true;
// 						for(int inner=0;inner<loop;inner++)
// 						{
// 							COb *incoil=m_palgstacklist->GetObject(inner);
// 							if((!incoil->AdoptSign)&&(tstack->SumWidth()+incoil->m_nWidth+70<=4700)&&coilnum<=4)
// 							{
// 								tstack->coil[coilnum++]=incoil;
// 								incoil->AdoptSign=true;
// 								if(atoi(outcoil->m_strCurve)>50)
// 							        HHcheck++;
// 								if(outcoil->PRI<tstack->MiniPri)
// 							        tstack->MiniPri=outcoil->PRI;
// 							}
// 							if(tstack->SumWidth()>=3800&&tstack->MiniPri<=40&&HHcheck>=2)
// 							{
// 								adopt=true;
// 								break;
// 							}
// 							if(coilnum>=4)
// 								break;
// 						}
// 						if(adopt)
// 							break;
// 						else
// 						{
// 							tstack->MiniPri=tstack->coil[0].PRI;
// 							for(int c=1;c<coilnum;c++)
// 							{
// 								tstack->coil[c].AdoptSign=false;
// 							    DelCoil(&tstack->coil[c]);
// 							}
// 							coilnum=1;
// 							HHcheck=1;
// 						}
// 					}
// 				}
// 				if(adopt)
// 				{
// 					tstack->SetOrder();
// 					tstack->furnace.Fur_type="HH";
// 					for(int m=0;m<ListS.GetCount();m++)
// 					{
// 						CStack ts=ListS.GetAt(ListS.FindIndex(m));
// 						if(ts.MiniPri>44&&ts.furnace.Fur_type=="HH")
// 						{
// 							total=total-ts.SumWeight();
// 							ListS.RemoveAt(ListS.FindIndex(m));
// 							break;
// 						}
// 					}
// 					ListS.AddTail(*tstack);
// 					total+=tstack->SumWeight();
// 					HHNeedToMove--;
// 					for(i=0;i<XN;i++)
// 					{
// 						if(tstack->coil[i].m_nOuter!=0)
// 						{
// 							int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
// 							coillist->Del(nIndex);
// 						}
// 					}
// 				}
// 			}
// 			delete tstack;
// 			while(m_palgstacklist->GetTotal()!=0)
// 			{
// 				m_palgstacklist->Del(m_palgstacklist->GetTotal()-1);
// 			}
// 			k++;
// 			if((HHSnum>=para[4]&&HHBnum>=para[3]&&HHNeedToMove==0)||k==coillist->GetTotal())
// 				break;
// 		}
// 	}
	return total;
}

void CMakeStack::AssembleStove(int *para,CMyList *coillist, CStack *tack, int nn)
{
	bool a=false;
	bool b=false;
	bool c=false;
	bool d=false;
	bool mix=false;
	bool adopt=false;
	bool IsAdd=false;
	bool IsDegrease=false;
	int e=0;                  //装入板卷的总高度
	int f=4700;               //炉子的总高度
	int j=0;                  //垛中板卷的个数
	int i;
//	bool IsNumed=false;
	
	/******设置聚类中心*******/
    COb *pCoil=coillist->GetObject(nn);
	tack->coil[0]=*pCoil;
	tack->Coilnum=pCoil->m_strCoilNum;
	j++;
	tack->Coil_Num++;
 	if (pCoil->m_strCoilNum=="114754200"||pCoil->m_strCoilNum=="114648100"||pCoil->m_strCoilNum=="114648000")//测试||pCoil->m_strCoilNum=="108178500"
 	{
 		int a=0;
 	}
	if (pCoil->m_strCoilNum=="112871100")//||pCoil->m_strCoilNum=="112883800"||pCoil->m_strCoilNum=="112868500")
	{
		int b=0;
	}
	if(tack->coil[0].Isused==true||tack->coil[0].IsLeave()==true)
		return;
	if(HHBnum>=para[3]&&HHSnum>=para[4])
	{
		if(atoi(tack->coil[0].m_strCurve)>40)
			return;
	}
	if(HHBnum>=para[3]&&NHBnum>=para[1])
	{
		if(tack->coil[0].m_nOuter>=2050)
			return;
	}
// 	if(NHBnum>=para[1]&&NHSnum>=para[2])
// 	{
// 		if(atoi(tack->coil[0].m_strCurve)<40)
// 			return;
// 	}

	int loop=coillist->GetTotal();  //循环次数
	for(int k=0;k<loop;k++)
	{
		COb *pCoil=coillist->GetObject(k);
		if(HHBnum>=para[3]&&NHBnum>=para[1])
		{
			if(pCoil->m_nOuter>=2050)
				continue;
		}
 //		if(pCoil->m_strCoilNum=="110703200"||pCoil->m_strCoilNum=="110721600"||pCoil->m_strCoilNum=="110523700"||pCoil->m_strCoilNum=="110523600")
		if(pCoil->m_strCoilNum=="112870300")
 			int a=0;
		pCoil->AdoptSign=false;     //是否被排进计划的标志位
		if (pCoil->m_strCoilNum=="114754200"||pCoil->m_strCoilNum=="114648100"||pCoil->m_strCoilNum=="114648000")//测试||pCoil->m_strCoilNum=="108178500"
 	{
 		int a=0;
 	}
		if(j==0)
		{
			tack->coil[0]=*pCoil;
			tack->Coilnum=pCoil->m_strCoilNum;
			j++;
			tack->Coil_Num++;
		}
		else if(j>0&&k!=nn)        //判断是否可以与中心板卷匹配
		{
				IsDegrease=false;
			a=tack->CurveMatch(tack->coil[0],*pCoil,0,5); //退火曲线匹配
			b=tack->ThickMatch(pCoil,6);                    //厚度匹配
			c=true;       //特殊出钢记号匹配
			d=!pCoil->IsLeave();
// 			if(atoi(tack->coil[0].m_strCurve)>40)
// 				IsDegrease=true;
// 			else if(tack->coil[0].m_strDegrease==pCoil->m_strDegrease)
				IsDegrease=true;
			if(a&&b&&c&&d&&IsDegrease&&pCoil->Isused==false)                                   //完全匹配
			{
				if((atoi(pCoil->m_strCurve)==1&&atoi(tack->coil[0].m_strCurve)==65)||(atoi(pCoil->m_strCurve)==65&&atoi(tack->coil[0].m_strCurve)==1))
					int a=0;
				m_palgstacklist->AddItem(pCoil);
			}
			else if(tack->MixMatch(*pCoil,0)&&(pCoil->IsMix()!=true)&&d&&IsDegrease&&pCoil->Isused==false)             //特殊搭配
			{
				m_palgstacklist->AddItem(pCoil);
				if((atoi(pCoil->m_strCurve)==1&&atoi(tack->coil[0].m_strCurve)==65)||(atoi(pCoil->m_strCurve)==65&&atoi(tack->coil[0].m_strCurve)==1))
					int a=0;
			}
		}
	}
	if(atoi(tack->coil[0].m_strCurve)<40)                 //判断炉子类型
		tack->furnace.Fur_type="NH";
	else
		tack->furnace.Fur_type="HH";
	
	/***************************************/
/*	FILE *fp;
    if((fp=fopen("my.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n\n",tack->coil[0].m_strCoilNum,tack->coil[0].m_nThick,tack->coil[0].m_nWeight,tack->coil[0].m_nWidth,tack->coil[0].m_strCurve,tack->coil[0].m_strTrademark,tack->coil[0].m_strOutmark,tack->coil[0].m_strOrderNum,tack->coil[0].m_nOuter,tack->coil[0].m_nStuffGroup,tack->coil[0].m_nSupplNum,tack->coil[0].m_strDate,tack->coil[0].m_strDegree);
	for(int m=0;m<m_palgstacklist->GetTotal();m++)
	{
		COb* pCoil=m_palgstacklist->GetObject(m);
		fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n",pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree);
	}
	fclose(fp);*/
	/**************************************/
	SetPRINUM(m_palgstacklist);                          //设置优先级
	MakeOrder(m_palgstacklist,pob);                      //按照优先级排序


	FILE *fp;
    if((fp=fopen("my.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n\n",tack->coil[0].m_strCoilNum,tack->coil[0].m_nThick,tack->coil[0].m_nWeight,tack->coil[0].m_nWidth,tack->coil[0].m_strCurve,tack->coil[0].m_strTrademark,tack->coil[0].m_strOutmark,tack->coil[0].m_strOrderNum,tack->coil[0].m_nOuter,tack->coil[0].m_nStuffGroup,tack->coil[0].m_nSupplNum,tack->coil[0].m_strDate,tack->coil[0].m_strDegree);
	for(int m=0;m<m_palgstacklist->GetTotal();m++)
	{
		COb* pCoil=m_palgstacklist->GetObject(m);
		fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n",pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree);
	}
	fclose(fp);

	int WidSta=4700;
	int loop1=m_palgstacklist->GetTotal();               //循环次数
	if(loop1!=0)
	{
		COb* pCoil;
		for(int m=0;m<loop1;m++)
		{
			if(tack->coil[0].m_nWidth>1520)
			{
			    MakeOrderSeclist(m_palgstacklist,1,tack);
			    for(int i=m;i<m_pseclist->GetTotal();i++)
				{
				    pCoil = m_pseclist->GetObject(i);
				    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				    e=tack->SumWidth()+pCoil->m_nWidth+70;
				    b=tack->ThickMatch(pCoil,5);
				    d=tack->OuterMatch(pCoil,5);
					mix=(!tack->ismix||pCoil->IsMix()==false);
				    if(a&&b&&d&&(e<f)&&adopt&&mix)
					{
					    tack->coil[j] = *pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    j++;
					    tack->Coil_Num++;
					    break;
					}
				    else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
					{
					    tack->coil[j]=*pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    j++;
					    tack->Coil_Num++;
						tack->ismix=true;
					    break;
					}
				
				}
			}
		    else if(tack->coil[0].m_nWidth<1200)
			{
			    MakeOrderSeclist(m_palgstacklist,2,tack);
			    for(int i=m;i<loop1;i++)
				{
			 	    pCoil = m_pseclist->GetObject(i);
				    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				    e=tack->SumWidth()+pCoil->m_nWidth+70;
				    b=tack->ThickMatch(pCoil,5);
				    d=tack->OuterMatch(pCoil,5);
					mix=(!tack->ismix||pCoil->IsMix()==false);
				    if(a&&b&&d&&(e<f)&&adopt&&mix)
					{
					    tack->coil[j] = *pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    j++;
					    tack->Coil_Num++;
					    break;
					}
				    else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
					{
					    tack->coil[j]=*pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    j++;
					    tack->Coil_Num++;
						tack->ismix=true;
					    break;
					}
				}
			}
		    else
			{
			    MakeOrderSeclist(m_palgstacklist,0,tack);
				/*****************************/
/*                 FILE *fp;
                    if((fp=fopen("my.txt","wt+"))==NULL)
					{
		                printf("Cannot open file strike any key exit!");
		                exit(1);
					}
	                fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n\n",tack->coil[0].m_strCoilNum,tack->coil[0].m_nThick,tack->coil[0].m_nWeight,tack->coil[0].m_nWidth,tack->coil[0].m_strCurve,tack->coil[0].m_strTrademark,tack->coil[0].m_strOutmark,tack->coil[0].m_strOrderNum,tack->coil[0].m_nOuter,tack->coil[0].m_nStuffGroup,tack->coil[0].m_nSupplNum,tack->coil[0].m_strDate,tack->coil[0].m_strDegree);
	                for(int n=0;n<m_pseclist->GetTotal();n++)
					{
		                COb* pCoil=m_pseclist->GetObject(n);
		                fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree,pCoil->PRINUM);
					}
	                fclose(fp);*/
					/*************/
			    for(int i=m;i<loop1;i++)
				{
				    pCoil = m_pseclist->GetObject(i);
				    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				    e=tack->SumWidth()+pCoil->m_nWidth+70;
				    b=tack->ThickMatch(pCoil,5);
				    d=tack->OuterMatch(pCoil,5);
					mix=(!tack->ismix||pCoil->IsMix()==false);
				    if(a&&b&&d&&(e<f)&&adopt&&mix)
					{
					    tack->coil[j] = *pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    j++;
 					    tack->Coil_Num++;
					    break;
					}
				    else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
					{
					    tack->coil[j]=*pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    j++;
					    tack->Coil_Num++;
						tack->ismix=true;
					    break;
					}
				}
			}
// 		    if(tack->SumWidth()>=WidSta&&j>1)
// 			{
// 			    j=1;
// 			    tack->Coil_Num=1;
// 			    coillist->GetObject(tack->coil[1].num)->AdoptSign=false;
// 			    DelCoil(&tack->coil[1]);
// 			    continue;
// 			}
		    if(j>1)
			{
			    WidSta=tack->SumWidth();
			    if(WidSta<2400)
				{
				    MakeOrderSeclist(m_palgstacklist,1,tack);
				    for(int i=0;i<loop1;i++)
					{
				        pCoil = m_pseclist->GetObject(i);
					    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				        a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				        e=tack->SumWidth()+pCoil->m_nWidth+70;
				        b=tack->ThickMatch(pCoil,5);
				        d=tack->OuterMatch(pCoil,5);
						mix=(!tack->ismix||pCoil->IsMix()==false);
				        if(a&&b&&d&&(e<f)&&adopt&&mix)
						{
					        tack->coil[j] = *pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
						}
				        else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
						{
					        tack->coil[j]=*pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
							tack->ismix=true;
						}
					    if(j>3)
						    break;
					}
				}
			    else
				{
				    MakeOrderSeclist(m_palgstacklist,2,tack);
     /*				FILE *fp;
                    if((fp=fopen("my.txt","wt+"))==NULL)
					{
		                printf("Cannot open file strike any key exit!");
		                exit(1);
					}
	                fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n\n",tack->coil[0].m_strCoilNum,tack->coil[0].m_nThick,tack->coil[0].m_nWeight,tack->coil[0].m_nWidth,tack->coil[0].m_strCurve,tack->coil[0].m_strTrademark,tack->coil[0].m_strOutmark,tack->coil[0].m_strOrderNum,tack->coil[0].m_nOuter,tack->coil[0].m_nStuffGroup,tack->coil[0].m_nSupplNum,tack->coil[0].m_strDate,tack->coil[0].m_strDegree);
	                for(int m=0;m<m_pseclist->GetTotal();m++)
					{
		                COb* pCoil=m_pseclist->GetObject(m);
		                fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree,pCoil->PRINUM);
					}
	                fclose(fp);*/
				    for(int i=0;i<loop1;i++)
					{
				        pCoil = m_pseclist->GetObject(i);
					    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				        a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				        e=tack->SumWidth()+pCoil->m_nWidth+70;
				        b=tack->ThickMatch(pCoil,5);
				        d=tack->OuterMatch(pCoil,5);
						mix=(!tack->ismix||pCoil->IsMix()==false);
				        if(a&&b&&d&&(e<f)&&adopt&&mix)
						{
					        tack->coil[j] = *pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
						}
				        else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
						{
					        tack->coil[j]=*pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
							tack->ismix=true;
						}
					    if(j>3)
						    break;
					}
				}
			}
			
		    if(((tack->Coil_Num>2&&deadline==false)||(tack->Coil_Num>2&&tack->coil[0].PRI<30&&deadline==false)))
			    break;
		    else
			{
			    j=1;
			    tack->Coil_Num=1;
				tack->ismix=false;
			    for(int i=1;i<XN;i++)
				{
				    if(tack->coil[i].m_nOuter!=0)
					{
					    coillist->GetObject(tack->coil[i].num)->AdoptSign=false;
					    DelCoil(&tack->coil[i]);
					}
				}
			}
			if(m+1==loop1&&!IsAdd&&(tack->coil[0].PRI<=2.4||tack->coil[0].m_nThick<=0.65||((tack->coil[0].m_strOutmark=="DT3480D1"||tack->coil[0].m_strOutmark=="DU3541D1")&&tack->coil[0].m_nThick<1.1)||((tack->coil[0].m_strCurve=="65"||atoi(tack->coil[0].m_strCurve)==5)&&tack->coil[0].m_nWidth>1600))
				&&(tack->coil[0].m_strCurve=="11"||tack->coil[0].m_strCurve=="12"||tack->coil[0].m_strCurve=="13"||tack->coil[0].m_strCurve=="34"||tack->coil[0].m_strCurve=="35"||tack->coil[0].m_strCurve=="36"||tack->coil[0].m_strCurve=="66"||tack->coil[0].m_strCurve=="67"||tack->coil[0].m_strCurve=="68"))
			{
				m=0;
				IsAdd=true;
				for(int k=0;k<loop;k++)
				{
		            COb *pCoil=coillist->GetObject(k);
		            pCoil->AdoptSign=false;     //是否被排进计划的标志位
		            if(j==0)
					{
			            tack->coil[0]=*pCoil;
			            tack->Coilnum=pCoil->m_strCoilNum;
			            j++;
			            tack->Coil_Num++;
					}
		            else if(j>0&&k!=nn)        //判断是否可以与中心板卷匹配
					{
			            a=tack->CurveMatch(tack->coil[0],*pCoil,0,5); //退火曲线匹配
			            b=tack->ThickMatch(pCoil,6);                    //厚度匹配
			            c=tack->Specmark(tack->coil[0],*pCoil);       //特殊出钢记号匹配
			            d=pCoil->IsLeave();
			            if(a&&b&&c&&d&&pCoil->IsLeave()!=true&&pCoil->Isused==false)                                   //完全匹配
						{
				            m_palgstacklist->AddItem(pCoil);
							loop1++;
						}
			            else if(tack->MixMatch(*pCoil,0)&&(pCoil->IsLeave()!=true)&&(pCoil->IsMix()!=true)&&d&&pCoil->Isused==false)             //特殊搭配
						{
				            m_palgstacklist->AddItem(pCoil);
							loop1++;
						}
					}
				}
			}
		}
	}
	int HHnum=0;

			for(int i=0;i<XN;i++)
			{
				if(tack->coil[i].m_nThick<0.65&&tack->coil[i].m_nThick!=0)
				{
					tack->thicksign=true;
				}
				if(atoi(tack->coil[i].m_strCurve)>60)
					HHnum++;
				if(tack->coil[i].PRI<tack->MiniPri&&tack->coil[i].m_nOuter!=0)
					tack->MiniPri=tack->coil[i].PRI;
			}
			if(HHnum>0)
				tack->furnace.Fur_type="HH";
			else
				tack->furnace.Fur_type="NH";
			for(i=0;i<XN;i++)
			{
				if(tack->coil[i].m_nOuter>2050)
				{
					tack->outersign=true;
					break;
				}
			}
			while(m_palgstacklist->GetTotal()!=0)
			{
				m_palgstacklist->Del(m_palgstacklist->GetTotal()-1);
                m_pseclist->Del(m_pseclist->GetTotal()-1);
			}
// 			tack->SetOrder();
// 			bool s=false;
// 			bool o=false;
// 			for(i=0;i<XN;i++)
// 			{
// 				if(tack->coil[i].m_nOuter!=0)
// 				{
// 					if(atoi(tack->coil[i].m_strCurve)==1)
// 						s=true;
// 					if(atoi(tack->coil[i].m_strCurve)==65)
// 						o=true;
// 				}
// 			}
// 			if(o&&s)
// 				int a=0;
	
}

void CMakeStack::MakeOrder(CMyList *list, COb *pob)
{
	int num=list->GetTotal();
	for(int i=0;i<num;i++)
	{
		CMyList &s_list=*list;
		CString bcoil=s_list[i].m_strCoilNum;
		int max=i;
		for(int j=i;j<list->GetTotal();j++)
		{
			if(s_list[max].PRI>=s_list[j].PRI)
			{
				if(s_list[max].PRI==s_list[j].PRI)
				{
					if(s_list[max].m_nWeight<s_list[j].m_nWeight)
					{
						bcoil=s_list[j].m_strCoilNum;
			            max=j;
					}
				}
				else
				{
				    float aa=s_list[max].PRI;
                    float aa1=s_list[j].PRI;
				    bcoil=s_list[j].m_strCoilNum;
			        max=j;
				}
			}
		    
		}
		if(i!=max)
		{
			COb *pOb=&s_list[max];
			list->Del(max);
			list->insert(i,pOb);	
		}
	} 
}

void CMakeStack::MakeOrderSeclist(CMyList *list, int num,CStack *tack)
{
	CMyList &s_list=*list;
	int i;
	while(m_pseclist->GetTotal()!=0)
	{
		m_pseclist->Del(m_pseclist->GetTotal()-1);
	}
	int *flag;
	flag=new int[list->GetTotal()];
	for(int k=0;k<list->GetTotal();k++)
	{
		flag[k]=0;
	}
	for(int i=0;i<list->GetTotal();i++)
	{
		if(s_list[i].m_nstate==1)
		{
			COb *ppOb=&s_list[i];
			m_pseclist->AddItem(ppOb);
			flag[i]=1;
		}
	}
	if(atoi(tack->coil[0].m_strCurve)==1||atoi(tack->coil[0].m_strCurve)==2)
	{
		for(int i=0;i<list->GetTotal();i++)
		{
			if(s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")
			{
				COb *ppOb=&s_list[i];
				m_pseclist->AddItem(ppOb);
				flag[i]=1;
			}
		}
	}
	//此处拥有提到的退火曲线号的板卷厚度在1.1-1.6之间的应该尽量排在一起
	if ((atoi(tack->coil[0].m_strCurve)==1||atoi(tack->coil[0].m_strCurve)==2||atoi(tack->coil[0].m_strCurve)==23||atoi(tack->coil[0].m_strCurve)==4||atoi(tack->coil[0].m_strCurve)==62||atoi(tack->coil[0].m_strCurve)==61||atoi(tack->coil[0].m_strCurve)==63||atoi(tack->coil[0].m_strCurve)==64)&&tack->coil[0].m_nThick>1.1&&tack->coil[0].m_nThick<1.6)
	{
		for (int i=0;i<list->GetTotal();i++)
		{
			if (s_list[i].m_nThick>1.1&&s_list[i].m_nThick<1.6)
			{
				COb *ppOb=&s_list[i];
				m_pseclist->AddItem(ppOb);
				flag[i]=1; 
			}
		}
	}
// 	for(i=0;i<list->GetTotal();i++)
// 		{
// 		     if(flag[i]!=1)
// 			 {
// 				 COb *ppOb=&s_list[i];
//                   m_pseclist->AddItem(ppOb);
// 			 }
// 		}
/*	if(tack->coil[0].m_strCurve=="11"||tack->coil[0].m_strCurve=="12")
	{
		for(int i=0;i<list->GetTotal();i++)
		{
			if(s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")
			{
				COb *ppOb=&s_list[i];
				m_pseclist->AddItem(ppOb);
				flag[i]=1;
			}
		}
	}*/
	if(num==1)
	{
		for(i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==1&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		for(i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==0&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		for(i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==2&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		
	}
	if(num==2)
	{
		for(i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==2&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		for( i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==0&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		for(i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==1&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
	}
	if(num==0)
	{
		
		for(i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==0&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		for( i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==1&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		for(i=0;i<list->GetTotal();i++)
		{
		     if(s_list[i].widthsign==2&&flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
		
	}
/*	for(int m=0;m<m_pseclist->GetTotal();m++)
	{
		COb *pCoil =m_pseclist->GetObject(m);
		cout<<pCoil->m_strCurve<<" "<<pCoil->m_strCoilNum<<endl;
	}*/
	delete []flag;

}

CString CMakeStack::Gettype(CStack *tack)
{
	int nh=0;
	int hh=0;
	for(int i=0;i<XN;i++)
	{
		if(tack->coil[i].m_nOuter!=0)
		{
			int curve=atoi(tack->coil[i].m_strCurve);
			if(curve>=60)
				hh++;
			else if(curve<60)
				nh++;
		}
	}
	if(nh>=2)
		return "NH";
	else 
		return "HH";

}

void CMakeStack::SpecialMatch(COb *pob, CStack *tack)
{
	int j=1;
	if(m_palgstacklist->GetTotal()!=0)
	{
		COb* pCoil;
		if(j==1)
		{
			SpecialOrder(m_palgstacklist,0);
			for(int i=0;i<m_pseclist->GetTotal();i++)
			{
				pCoil=m_pseclist->GetObject(i);
				bool a=tack->CurveMatch(tack->coil[0],pob[pCoil->number],0,5);
				bool b=tack->ThickMatch(&pob[pCoil->number],5);
				bool c=!pob[pCoil->number].AdoptSign;
				int e=tack->SumWidth()+pob[pCoil->number].m_nWidth+70;
				if(a&&c&&(e<4700))
				{
					tack->coil[j]=pob[pCoil->number];
					pob[pCoil->number].AdoptSign=true;
					j++;
					break;
				}
				
			}
		}
		if(j==2)
		{
			SpecialOrder(m_palgstacklist,1);
			for(int i=0;i<m_pseclist->GetTotal();i++)
			{
				pCoil=m_pseclist->GetObject(i);
				bool a=(pob[pCoil->number].m_strCurve=="2"||pob[pCoil->number].m_strCurve=="1");
				bool b=tack->ThickMatch(&pob[pCoil->number],5);
				bool c=!pob[pCoil->number].AdoptSign;
				int e=tack->SumWidth()+pob[pCoil->number].m_nWidth+70;
				if(a&&b&&c&&(e<4700))
				{
					tack->coil[j]=pob[pCoil->number];
					pob[pCoil->number].AdoptSign=true;
					j++;
					break;
				}
				
			}
		}
		if(j==3)
		{
			SpecialOrder(m_palgstacklist,1);
			for(int i=0;i<m_pseclist->GetTotal();i++)
			{
				pCoil=m_pseclist->GetObject(i);
				bool a=(pob[pCoil->number].m_strCurve=="2"||pob[pCoil->number].m_strCurve=="1");
				bool b=tack->ThickMatch(&pob[pCoil->number],5);
				bool c=!pob[pCoil->number].AdoptSign;
				int e=tack->SumWidth()+pob[pCoil->number].m_nWidth+70;
				if(a&&b&&c&&(e<4700))
				{
					tack->coil[j]=pob[pCoil->number];
					pob[pCoil->number].AdoptSign=true;
					j++;
					break;
				}
				
			}
		}
	}


}

void CMakeStack::SpecialOrder(CMyList *list, int num)
{
	CMyList &s_list=*list;
	int i;
	m_pseclist=new CMyList;
	if(num==0)
	{
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")&&s_list[i].m_nWeight>=40)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")&&s_list[i].m_nWeight>=30&&s_list[i].m_nWeight<40)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")&&s_list[i].m_nWeight>=20&&s_list[i].m_nWeight<30)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")&&s_list[i].m_nWeight>=10&&s_list[i].m_nWeight<20)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve!="11"&&s_list[i].m_strCurve!="12")&&s_list[i].m_nWeight>=40)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve!="11"&&s_list[i].m_strCurve!="12")&&s_list[i].m_nWeight>=30&&s_list[i].m_nWeight<40)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve!="11"&&s_list[i].m_strCurve!="12")&&s_list[i].m_nWeight>=20&&s_list[i].m_nWeight<30)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve!="11"&&s_list[i].m_strCurve!="12")&&s_list[i].m_nWeight>=10&&s_list[i].m_nWeight<20)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}

	}
	if(num==1)
	{
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve=="1"||s_list[i].m_strCurve=="2")&&s_list[i].m_nWeight>=30)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve=="1"||s_list[i].m_strCurve=="2")&&s_list[i].m_nWeight>=20&&s_list[i].m_nWeight<30)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve=="1"||s_list[i].m_strCurve=="2")&&s_list[i].m_nWeight>=10&&s_list[i].m_nWeight<20)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve!="1"&&s_list[i].m_strCurve!="2")&&s_list[i].m_nWeight>=30)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
		for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve!="1"&&s_list[i].m_strCurve!="2")&&s_list[i].m_nWeight>=20&&s_list[i].m_nWeight<30)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
        for(i=0;i<list->GetTotal();i++)
		{
			if((s_list[i].m_strCurve!="1"&&s_list[i].m_strCurve!="2")&&s_list[i].m_nWeight>=10&&s_list[i].m_nWeight<20)
			{
//				COb *pOb=new COb(s_list[i]);
				m_pseclist->AddItem(s_list[i]);
			}
		}
	}
}



void CMakeStack::DelCoil(COb *pob)
{
	pob->AdoptSign=false;
	pob->index=0;
	pob->m_nOuter=0;
	pob->m_nstate=0;
	pob->m_nStoveNum=0;
	pob->m_nStuffGroup="";
	pob->m_nSupplNum="";
	pob->m_nThick=0;
	pob->m_nWeight=0;
	pob->m_nWidth=0;
	pob->m_strCoilNum="";
	pob->m_strCurve="";
	pob->m_strDate="";
	pob->m_strDegree="";
	pob->m_strOrderNum="";
	pob->m_strOutmark="";
}

int CMakeStack::DDQ(CStack *ts,int Long,int Short)
{
	int falg;
	if(atoi(ts->coil[0].m_strCurve)==4||atoi(ts->coil[0].m_strCurve)==5||atoi(ts->coil[0].m_strCurve)==13||atoi(ts->coil[0].m_strCurve)==23||atoi(ts->coil[0].m_strCurve)==63||atoi(ts->coil[0].m_strCurve)==64||atoi(ts->coil[0].m_strCurve)==65||atoi(ts->coil[0].m_strCurve)==68)
	{
		if(Long_NUM>=Long)
			falg=0;
		else 
		    falg=1;
	}
	else
	{
		if((NHBnum+NHSnum+HHBnum+HHSnum-Long_NUM)>Short)
			falg=0;
		else
		    falg=2;
	}
	return 2;
}

void CMakeStack::mainR(CList<COb,COb> &RList,CList<CStack,CStack> &StackList,COb *pob,int *para,sttc_para mypara)
{
// 	float TotalW=0;
// 	CMyList *coillist;                        //原始钢卷链表
// 	coillist=new CMyList;
// 	MakeOrder(pob,para[0]);              //按优先级和重量排序
// //    CMainFrame* pMf = (CMainFrame*)AfxGetMainWnd();
// //	CC4Doc* pDoc = (CC4Doc*)pMf->GetActiveDocument();
// // 	for(int i=0;i<pDoc->m_pMylist->GetTotal();i++)
// // 	{
// // 		COb* pob =new COb(pDoc->m_pMylist->GetObject(i));
// // 		coillist->AddItem(pob);
// // 	}
// //	int FulHnum=0;
// 	FulHnum=0;
// 	NHWeight=0;
// 	float TotalWeight=0;
// 	float recorde=0;
// 	CString str;
// 	int type=1;
// 	while (FulHnum<12||NHWeight<3000)
// 	{
// 		stage=1;
// 		if(type<=4)
// 		{
// 			str.Format("%d",type);
// 			for(int i=0;i<para[0];i++)              //产生钢卷原始数据链表
// 			{
// 		        if(pob[i].m_strstate==str)
// 				{
// 			        COb* pOb1=new COb(&pob[i]);
// 		            coillist->AddItem(pOb1);
// 				}
// 			}
// 			type++;
// 		}
// 		for(int i=0;i<coillist->GetTotal();i++)
// 		{
// 			coillist->GetObject(i)->num=i;
// 		}
// 
// 		/*************************提需求满足日常生产部分HH:12炉，NH:3000t*********************************/
// 		CStack *tstack;
// 		int counter=0;
// 		bool flag=false;
// 		for (int k=0;k<coillist->GetTotal();k++)
// 		{
// 			if(k==41)
// 				int a=0;
// 			flag=false;
// 			tstack=new CStack;
// 			AssembleStove1(para,coillist,tstack,k);
// 			if((tstack->SumWeight()>=88||tstack->SumWidth()>=4400)&&FulHnum<12&&tstack->furnace.Fur_type=="HH")
// 			{
// 				flag=true;
// 				tstack->normal=true;
// 				StackList.AddTail(*tstack);
// 			    FulHnum++;
// 				TotalWeight=TotalWeight+tstack->SumWeight();
// 				counter=0;
//                 for(int i=0;i<XN;i++)
// 				{
// 				    if(tstack->coil[i].m_nOuter!=0)
// 					{
// 				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
// 					    coillist->GetObject(nIndex)->Isused=true;
// 					}
// 				}
// 			}
// 			else if((tstack->SumWeight()>88||tstack->SumWidth()>=4400)&&NHWeight<3000&&tstack->furnace.Fur_type=="NH")
// 			{
// 				flag=true;
// 				tstack->normal=true;
// 				StackList.AddTail(*tstack);
// 				TotalWeight=TotalWeight+tstack->SumWeight();
// 				NHWeight+=tstack->SumWeight();
// 				counter=0;
//                 for(int i=0;i<XN;i++)
// 				{
// 				    if(tstack->coil[i].m_nOuter!=0)
// 					{
// 				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
// 					    coillist->GetObject(nIndex)->Isused=true;
// 					}
// 				}
// 			}
// 			else 
// 			{
// 				for(int i=0;i<XN;i++)
// 				{
// 				    if(tstack->coil[i].m_nOuter!=0)
// 					{
// 				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
// 					    coillist->GetObject(nIndex)->AdoptSign=false;
// 					}
// 				}
// 				counter++;
// 			}
// 			delete tstack;
// // 			if(flag==true)
// // 				for(int i=0;i<coillist->GetTotal();i++)
// // 			        coillist->GetObject(i)->num=i; 
// 			if(NHWeight>=3000&&FulHnum>=12)
// 				break;
// 		}
// 		if(TotalWeight-recorde<0.00001)
// 			break;
// 		recorde=TotalWeight;
// 	}
// 	/****************************************加入交换*****************************************/
//  	CStack ts;
// // 	bool a=false;
// // 	bool b=false;
// // 	bool d=false;
// // 	bool c=false;
// // 	bool f=false;
// // 	int w=0;
// // 	int e=0;
// // 	for(i=0;i<StackList.GetCount();i++)
// // 	{
// // 		ts=StackList.GetAt(StackList.FindIndex(i));
// // 		for(int k=0;k<XN;k++)
// // 		{
// // 			if(ts.coil[k].m_nOuter!=0&&ts.coil[k].m_strCoilNum!=ts.Coilnum&&ts.coil[k].m_nstate!=1)
// // 			{
// // 				for(int m=0;m<coillist->GetTotal();m++)
// // 				{
// // 					COb *pCoil=coillist->GetObject(m);
// // 					a=ts.CurveMatch(ts.coil[0],*pCoil,2,k);
// // 					e=ts.SumWidth()+pCoil->m_nWidth-ts.coil[k].m_nWidth;
// // 				    w=TotalW+pCoil->m_nWeight-ts.coil[k].m_nWeight;
// // 				    b=ts.ThickMatch(pCoil,k);
// // 				    d=ts.OuterMatch(pCoil,k);
// // 					c=(pCoil->m_nstate)||((!pCoil->m_nstate)&&(!ts.coil[k].m_nstate));
// // 					f=ts.Testgrade(pCoil);
// // 					if(a&&b&&d&&(e<4700)&&(w>TotalW)&&c&&f&&(pCoil->PRI<=ts.coil[k].PRI)&&!pCoil->IsLeave())
// // 					{
// // 						COb pob=StackList.GetAt(StackList.FindIndex(i)).coil[k];
// // 						ts.coil[k]=*pCoil;
// // 						StackList.SetAt(StackList.FindIndex(i),ts);
// // //						stacklist1.GetAt(stacklist1.FindIndex(i)).coil[k]=*pCoil;
// // 						coillist->Del(m);
// // 						coillist->AddItem(&pob);
// // 						TotalW=w;
// // 					}
// // 				}
// // 			}
// // 		}
// // 		StackList.GetAt(StackList.FindIndex(i)).SetOrder();
// // 	}
// 	/******************************第一部分编排结束*******************************/
// 
//     /****************************第二部分按优先级编排*****************************/
// // 	for(i=0;i<coillist->GetTotal();i++)
// // 	{
// // 		coillist->GetObject(i)->num=i;
// // 	}
// 	recorde=0;
// 	stage=2;
//  	while (TotalWeight<10000)
//  	{
// 		if(type<=4)
// 		{
// 			str.Format("%d",type);
// 			for(int i=0;i<para[0];i++)              //产生钢卷原始数据链表
// 			{
// 		        if(pob[i].m_strstate==str)
// 				{
// 			        COb* pOb1=new COb(&pob[i]);
// 		            coillist->AddItem(pOb1);
// 				}
// 			}
// 			type++;
// 		}
// 		for(int i=0;i<coillist->GetTotal();i++)
// 		{
// 			coillist->GetObject(i)->num=i;
// 		}
// 		CStack *tstack;
// 		int counter=0;
// 		bool flag=false;
// 		for (int k=0;k<coillist->GetTotal();k++)
// 		{
// 			flag=false;
// 			tstack=new CStack;
// 			AssembleStove(para,coillist,tstack,k);
// 			if((tstack->SumWeight()>=80||tstack->SumWidth()>=3800))
// 			{
// 				flag=true;
// 				StackList.AddTail(*tstack);
// 				TotalWeight=TotalWeight+tstack->SumWeight();
// 			    FulHnum++;
// 				counter=0;
//                 for(int i=0;i<XN;i++)
// 				{
// 				    if(tstack->coil[i].m_nOuter!=0)
// 					{
// 				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
// 					    coillist->GetObject(nIndex)->Isused=true;
// 					}
// 				}
// 			}
// // 			else if((tstack->SumWeight()>88||tstack->SumWidth()>=4400)&&TotalWeight<3000&&tstack->furnace.Fur_type=="NH")
// // 			{
// // 				flag=true;
// // 				StackList.AddTail(*tstack);
// // 				TotalWeight=TotalWeight+tstack->SumWeight();
// // 				counter=0;
// //                 for(int i=0;i<XN;i++)
// // 				{
// // 				    if(tstack->coil[i].m_nOuter!=0)
// // 					{
// // 				        int nIndex=coillist->FindCoil(tstack->coil[i].m_strCoilNum,&tstack->coil[i]);
// // 					    coillist->Del(nIndex);
// // 					}
// // 				}
// // 			}
// 			else counter++;
// 			delete tstack;
// // 			if(flag==true)
// // 				for(int i=0;i<coillist->GetTotal();i++)
// // 			        coillist->GetObject(i)->num=i; 
// 			if(TotalWeight>=10000)
// 				break;
// 		}
//  		if(TotalWeight-recorde<0.0001)
//  			break;
//  		recorde=TotalWeight;
// 	}
//     
// 
// // 	for(i=0;i<StackList.GetCount();i++)
// // 	{
// // 		ts=StackList.GetAt(StackList.FindIndex(i));
// // 		for(int k=0;k<XN;k++)
// // 		{
// // 			if(ts.coil[k].m_nOuter!=0&&ts.coil[k].m_strCoilNum!=ts.Coilnum&&ts.coil[k].m_nstate!=1)
// // 			{
// // 				for(int m=0;m<coillist->GetTotal();m++)
// // 				{
// // 					COb *pCoil=coillist->GetObject(m);
// // 					a=ts.CurveMatch(ts.coil[0],*pCoil,2,k);
// // 					e=ts.SumWidth()+pCoil->m_nWidth-ts.coil[k].m_nWidth;
// // 				    w=TotalW+pCoil->m_nWeight-ts.coil[k].m_nWeight;
// // 				    b=ts.ThickMatch(pCoil,k);
// // 				    d=ts.OuterMatch(pCoil,k);
// // 					c=(pCoil->m_nstate)||((!pCoil->m_nstate)&&(!ts.coil[k].m_nstate));
// // 					f=ts.Testgrade(pCoil);
// // 					if(a&&b&&d&&(e<4700)&&(w>TotalW)&&c&&f&&(pCoil->PRI<=ts.coil[k].PRI)&&!pCoil->IsLeave())
// // 					{
// // 						COb pob=StackList.GetAt(StackList.FindIndex(i)).coil[k];
// // 						ts.coil[k]=*pCoil;
// // 						StackList.SetAt(StackList.FindIndex(i),ts);
// // //						stacklist1.GetAt(stacklist1.FindIndex(i)).coil[k]=*pCoil;
// // 						coillist->Del(m);
// // 						coillist->AddItem(&pob);
// // 						TotalW=w;
// // 					}
// // 				}   
// // 			}
// // 		}
// // 		StackList.GetAt(StackList.FindIndex(i)).SetOrder();
// // 	}
// 	for(int k=0;k<para[0];k++)
// 	{
// 		BOOL aa;
// 		aa=FALSE;
//         for(int i=0;i<StackList.GetCount();i++)
// 		{
// 			for(int j=0;j<XN;j++)
// 			{         
// 			    if(StackList.GetAt(StackList.FindIndex(i)).coil[j].m_nOuter!=0)
// 				{
// 				
// 					if(pob[k].m_strCoilNum==StackList.GetAt(StackList.FindIndex(i)).coil[j].m_strCoilNum)
// 					{
// 						aa=TRUE;
// 						break;
// 					}
// 				}
// 			}
// 			if(aa)
// 				break;
// 		}
// 		if(!aa)
// 		{
//              RList.AddTail(pob[k]);
// 		}
// 	}
// 
// 	/***************************************输出结果**********************************************/
// 	FILE *fp;
// 	int BNHnum=0;
// 	int SNHnum=0;
// 	int BHHnum=0;
// 	int SHHnum=0;
// 	int EBnerB=0;
// 	int EBnerS=0;
// 	if((fp=fopen("需求计划结果.txt","wt+"))==NULL) 
// 	{
// 		printf("Cannot open file strike any key exit!");
// 		exit(1);
// 	}
// 	 float ww = 0;
// 	 float wh=0;
// 	 for(i=0;i<StackList.GetCount();i++)
// 	 {  
// 		//垛与炉子搭配
//   		ts=StackList.GetAt(StackList.FindIndex(i));
// 		//ts.furnace.Fur_type;
// 		if(ts.furnace.Fur_type=="NH"&&ts.outersign==false&&ts.SumWeight()<99)
// 		{
// 			ts.m_nStoveNum=3001+SNHnum;
// 			for(int j=0;j<XN;j++)
// 			{         //给钢卷加上炉子号
// 				if(ts.coil[j].m_nOuter!=0)
// 				{
// 					ts.coil[j].m_nStoveNum = 3001+SNHnum;
// 					
// 					ts.furnace.Fur_type="NHS";
// 					fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
// 				}
// 			}
// 			fprintf(fp,"\n");
// 			float sumweight;
// 			sumweight=StackList.GetAt(StackList.FindIndex(i)).SumWeight();
// 		    float sumwidth;
// 			sumwidth=StackList.GetAt(StackList.FindIndex(i)).SumWidth();
// 			StackList.SetAt(StackList.FindIndex(i),ts);
// 			SNHnum++;
// 		}
// 		else if(ts.furnace.Fur_type=="NH")
// 		{
// 			ts.m_nStoveNum=1001+BNHnum;
// 			for(int j=0;j<XN;j++)
// 			{         //给钢卷加上炉子号
// 				if(ts.coil[j].m_nOuter!=0)
// 				{
// 					ts.coil[j].m_nStoveNum = 1001+BNHnum;
// 					
// 					ts.furnace.Fur_type="NHB";
// 					fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
// 				}
// 			}
// 			fprintf(fp,"\n");
// 			float sumweight;
// 			sumweight=StackList.GetAt(StackList.FindIndex(i)).SumWeight();
// 			float sumwidth;
// 			sumwidth=StackList.GetAt(StackList.FindIndex(i)).SumWidth();
// 			StackList.SetAt(StackList.FindIndex(i),ts);
// 			BNHnum++;
// 		}
// 		else if(ts.furnace.Fur_type=="HH"&&ts.outersign==false&&ts.SumWeight()<99)
// 		{
// 			ts.m_nStoveNum=4001+SHHnum;
// 			for(int j=0;j<XN;j++)
// 			{         //给钢卷加上炉子号
// 				if(ts.coil[j].m_nOuter!=0)
// 				{
// 					ts.coil[j].m_nStoveNum = 4001+SHHnum;
// 					
// 					ts.furnace.Fur_type="HHS";
// 					fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
// 				}
// 			}
// 			fprintf(fp,"\n");
// 			float sumweight;
// 			sumweight=StackList.GetAt(StackList.FindIndex(i)).SumWeight();
// 			float sumwidth;
// 			sumwidth=StackList.GetAt(StackList.FindIndex(i)).SumWidth();
// 			StackList.SetAt(StackList.FindIndex(i),ts);
// 			SHHnum++;
// 		}
// 		else if(ts.furnace.Fur_type=="HH")
// 		{
// 			for(int j=0;j<XN;j++)
// 			{         //给钢卷加上炉子号
// 				if(ts.coil[j].m_nOuter!=0)
// 				{
// 					ts.coil[j].m_nStoveNum = 2001+BHHnum;
// 					ts.m_nStoveNum=2001+BHHnum;
// 					ts.furnace.Fur_type="HHB";
// 					fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
// 				}
// 			}
// 			fprintf(fp,"\n");
// 			float sumweight;
// 			sumweight=StackList.GetAt(StackList.FindIndex(i)).SumWeight();
// 			float sumwidth;
// 			sumwidth=StackList.GetAt(StackList.FindIndex(i)).SumWidth();
// 			StackList.SetAt(StackList.FindIndex(i),ts);
// 			BHHnum++;
// 		}
// 		else if(ts.furnace.Fur_type=="EBB"&&EBnerB<para[6])
// 		{
// 			for(int j=0;j<XN;j++)
// 			{         //给钢卷加上炉子号
// 				if(ts.coil[j].m_nOuter!=0)
// 				{
// 					ts.coil[j].m_nStoveNum = 5001+EBnerB;
// 					ts.m_nStoveNum=5001+EBnerB;
// 					ts.furnace.Fur_type="EBB";
// 					fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
// 				}
// 			}
// 			fprintf(fp,"\n");
// 			float sumweight;
// 			sumweight=StackList.GetAt(StackList.FindIndex(i)).SumWeight();
// 			float sumwidth;
// 			sumwidth=StackList.GetAt(StackList.FindIndex(i)).SumWidth();
// 			StackList.SetAt(StackList.FindIndex(i),ts);
// 			EBnerB++;
// 		}
// 		else if(ts.furnace.Fur_type=="EBS"&&EBnerS<para[7])
// 		{
// 			for(int j=0;j<XN;j++)
// 			{         //给钢卷加上炉子号
// 				if(ts.coil[j].m_nOuter!=0)
// 				{
// 					ts.coil[j].m_nStoveNum = 6001+EBnerS;
// 					ts.m_nStoveNum=6001+EBnerS;
// 					ts.furnace.Fur_type="EBS";
// 					fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
// 				}
// 			}
// 			fprintf(fp,"\n");
// 			float sumweight;
// 			sumweight=StackList.GetAt(StackList.FindIndex(i)).SumWeight();
// 			float sumwidth;
// 			sumwidth=StackList.GetAt(StackList.FindIndex(i)).SumWidth();
// 			StackList.SetAt(StackList.FindIndex(i),ts);
// 			EBnerB++;
// 		}
// 	 }
// 	 while(coillist->GetTotal()!=0)
// 	 {
// 		 delete coillist->GetObject(coillist->GetTotal()-1);
// 		 coillist->Del(coillist->GetTotal()-1);
// 	}
}

void CMakeStack::AssembleEB(int *para, CMyList *coillist,CList <CStack,CStack> &ListS,int Short,int Long)
{
	int k,i;
	if(EBB<para[6]||EBS<para[7])
	{
		float total=0;
	bool a=false;
	bool b=false;
	bool d=false;
	bool e=false;
	bool adopt=false;
	int coilnum=0;
	CMyList *GetEBList=new CMyList;
	for(i=0;i<coillist->GetTotal();i++)
	{
		COb *pCoil=coillist->GetObject(i);
		if((atoi(pCoil->m_strCurve)==1||atoi(pCoil->m_strCurve)==2)&&(pCoil->IsLeave()!=true))
			if(pCoil->m_nThick>1.2)
				if(atoi(pCoil->m_strDegree)==2&&pCoil->m_strDegrease!="1")
					if(pCoil->m_strOutmark=="AP1056E1"||pCoil->m_strOutmark=="AP0740D5")
					{
						pCoil->AdoptSign=false;
						GetEBList->AddItem(pCoil);
					}
	}
//	MakeOrder(GetEBList,pob);
	int num=GetEBList->GetTotal();
	
	for(i=0;i<GetEBList->GetTotal();i++)
	{
		CStack *ts=new CStack;
		COb *pCoil=GetEBList->GetObject(i);
		SetPRINUM(GetEBList);
		ts->coil[0]=*pCoil;
		coilnum=1;
		ts->Coil_Num=1;
		if(ts->coil[0].m_nWidth>1520)
		{
			MakeOrderSeclist(GetEBList,1,ts);
			for(int j=0;j<GetEBList->GetTotal();j++)
			{
				pCoil = m_pseclist->GetObject(j);
				if(ts->coil[0].m_strCoilNum!=pCoil->m_strCoilNum)
				{
					adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=ts->CurveMatch(ts->coil[0],*pCoil,1,5);
				    e=ts->SumWidth()+pCoil->m_nWidth+70;
				    b=ts->ThickMatch(pCoil,5);
				    d=ts->OuterMatch(pCoil,5);
				    if(a&&b&&d&&(e<4700)&&adopt)
					{
					    ts->coil[coilnum] = *pCoil;
				        coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    coilnum++;
					    ts->Coil_Num++;
					    break;
					}
				}
				
			}
		}
		else if(ts->coil[0].m_nWidth<1200)
		{
			MakeOrderSeclist(GetEBList,2,ts);
			for(int j=0;j<GetEBList->GetTotal();j++)
			{
				pCoil = m_pseclist->GetObject(j);
				if(ts->coil[0].m_strCoilNum!=pCoil->m_strCoilNum)
				{
					adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=ts->CurveMatch(ts->coil[0],*pCoil,1,5);
				    e=ts->SumWidth()+pCoil->m_nWidth+70;
				    b=ts->ThickMatch(pCoil,5);
				    d=ts->OuterMatch(pCoil,5);
				    if(a&&b&&d&&(e<4700)&&adopt)
					{
					    ts->coil[coilnum] = *pCoil;
				        coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    coilnum++;
					    ts->Coil_Num++;
					    break;
					}
				}
				
			}
		}
		else
		{
			MakeOrderSeclist(GetEBList,0,ts);
			for(int j=0;j<GetEBList->GetTotal();j++)
			{
				pCoil = m_pseclist->GetObject(j);
				if(ts->coil[0].m_strCoilNum!=pCoil->m_strCoilNum)
				{
					adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=ts->CurveMatch(ts->coil[0],*pCoil,1,5);
				    e=ts->SumWidth()+pCoil->m_nWidth+70;
				    b=ts->ThickMatch(pCoil,5);
				    d=ts->OuterMatch(pCoil,5);
				    if(a&&b&&d&&(e<4700)&&adopt)
					{
					    ts->coil[coilnum] = *pCoil;
				        coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    coilnum++;
					    ts->Coil_Num++;
					    break;
					}
				}
				
			}
		}
		if(ts->SumWidth()<2400)
		{
			MakeOrderSeclist(GetEBList,1,ts);
			for(int j=0;j<GetEBList->GetTotal();j++)
			{
				pCoil = m_pseclist->GetObject(j);
				if(ts->coil[0].m_strCoilNum!=pCoil->m_strCoilNum)
				{
					adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=ts->CurveMatch(ts->coil[0],*pCoil,1,5);
				    e=ts->SumWidth()+pCoil->m_nWidth+70;
				    b=ts->ThickMatch(pCoil,5);
				    d=ts->OuterMatch(pCoil,5);
				    if(a&&b&&d&&(e<4700)&&adopt)
					{
					    ts->coil[coilnum] = *pCoil;
				        coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    coilnum++;
					    ts->Coil_Num++;
					}
					if(coilnum>=3)
						break;
				}
				
			}
		}
		else
		{
			MakeOrderSeclist(GetEBList,0,ts);
			for(int j=0;j<GetEBList->GetTotal();j++)
			{
				pCoil = m_pseclist->GetObject(j);
				if(ts->coil[0].m_strCoilNum!=pCoil->m_strCoilNum)
				{
					adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=ts->CurveMatch(ts->coil[0],*pCoil,1,5);
				    e=ts->SumWidth()+pCoil->m_nWidth+70;
				    b=ts->ThickMatch(pCoil,5);
				    d=ts->OuterMatch(pCoil,5);
				    if(a&&b&&d&&(e<4700)&&adopt)
					{
					    ts->coil[coilnum] = *pCoil;
				        coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    coilnum++;
					    ts->Coil_Num++;
					}
					if(coilnum>=3)
						break;
				}
				
			}
		}
		for(k=0;k<XN;k++)
		{
			if(ts->coil[k].m_nOuter>2050)
			{
				ts->outersign=true;
				break;
			}
		}
		if (ts->SumWeight()>80&&ts->SumWeight()<99&&ts->Coil_Num>=3&&ts->outersign!=true&&EBS<para[7])
		{
			ts->SetOrder();
			ts->furnace.Fur_type="EBS";
			ListS.AddTail(*ts);
			total+=ts->SumWeight();
			EBS++;
            for(k=0;k<XN;k++)
			{
			    if(ts->coil[k].m_nOuter!=0)
				{
			        int nIndex=coillist->FindCoil(ts->coil[k].m_strCoilNum,&ts->coil[k]);
					int nIndex1=GetEBList->FindCoil(ts->coil[k].m_strCoilNum,&ts->coil[k]);
				    coillist->Del(nIndex);
					GetEBList->Del(nIndex1);
				}
			}
			if(DDQ(ts,Long,Short)==1)
				Long_NUM++;
			delete ts;
		    for(k=0;k<coillist->GetTotal();k++)
			{
			    coillist->GetObject(k)->num=k;
			}
		}
		else if(ts->SumWeight()>80&&ts->Coil_Num>=3&&EBB<para[6])
		{
			ts->SetOrder();
			ts->furnace.Fur_type="EBB";
			ListS.AddTail(*ts);
			total+=ts->SumWeight();
			EBB++;
            for(k=0;k<XN;k++)
			{
			    if(ts->coil[k].m_nOuter!=0)
				{
			        int nIndex=coillist->FindCoil(ts->coil[k].m_strCoilNum,&ts->coil[k]);
					int nIndex1=GetEBList->FindCoil(ts->coil[k].m_strCoilNum,&ts->coil[k]);
				    coillist->Del(nIndex);
					GetEBList->Del(nIndex1);
				}
			}
			if(DDQ(ts,Long,Short)==1)
				Long_NUM++;
			delete ts;
		    for(k=0;k<coillist->GetTotal();k++)
			{
			    coillist->GetObject(k)->num=k;
			}
		}
		else
			delete ts;
		if(EBB==para[6]&&EBS==para[7])
			break;
	}
	}	
}

void CMakeStack::Yuliu(CMyList *list,CMyList *Beforelist)
{
// 	CMyList *templist=new CMyList;    //链表存储前库宽料及在库窄料进行预编排
// //	CMyList *templist1=new CMyList;    //另一链表用于挑出搭配在库紧急宽料的窄板卷
// //    Remainlist=new CMyList;
// 	int loop=0;
// 	int index=0;
// 	int Befornum=0;
// //	loop=Beforelist->GetTotal(); //前库板卷
// 	CMainFrame* pMf = (CMainFrame*)AfxGetMainWnd();
// 	CC4Doc *pDoc=(CC4Doc*)pMf->GetActiveDocument();
//     while(pDoc->m_pQueryList->GetTotal())
// 		pDoc->m_pQueryList->Del(0);
// 
// 	loop=list->GetTotal();
// //	int index=0;
// 	CList<CStack,CStack> YuliuStacklist;  //组垛链表
// 	
// 	for(int k=0;k<Beforelist->GetTotal();k++)
// 	{
// 		COb temp=Beforelist->GetObject(k);
// 		if(!(temp.m_strstate=="1"||temp.m_strstate=="2"))
// 			continue;
// 		if((temp.m_nThick<=0.65&&(temp.m_strCurve=="11"||temp.m_strCurve=="12"||temp.m_strCurve=="13"))||((temp.m_strOutmark=="DT3480D1"||temp.m_strOutmark=="DU3541D1")&&temp.m_nThick<1.1)||((temp.m_strCurve=="65"||atoi(temp.m_strCurve)==5)&&temp.m_nWidth>1600))
// 		{
// 			COb *temp1=new COb(temp);
// 			temp1->num=index;
// 			index++;
// 			templist->AddItem(temp1);
// 		}
// 	}
// 	for(k=0;k<loop;k++)
// 	{
// 		COb temp=list->GetObject(k);
// 		COb *temp1=new COb(temp);
// 		temp1->num=index;
// 		index++;
// 		templist->AddItem(temp1);
// 	}
// 	CStack *tstack;
// 	int para[8];                     //设置参数，由于AssembleStove需要这个参数，所以形式上写了一下，没有具体意义
// 	para[0]=templist->GetTotal();
// 	para[1]=20;
// 	para[2]=20;
// 	para[3]=20;
// 	para[4]=20;
// 	para[5]=20;
// 	para[6]=20;
// 	para[7]=20;
// 	para[8]=20;
// 	int Yuliunum1=0;
// 	int Yuliunum2=0;
// 	int Yuliunum3=0;
// 	bool flag=false;
// 
// 	for(int i=0;i<templist->GetTotal();i++)
// 	{
// 		COb temp=templist->GetObject(i);
// 		if(!(temp.m_nThick<=0.65||((temp.m_strOutmark=="DT3480D1"||temp.m_strOutmark=="DU3541D1")&&temp.m_nThick<1.1)||((temp.m_strCurve=="65"||atoi(temp.m_strCurve)==5)&&temp.m_nWidth>1600)))
// 			continue;
// 		tstack=new CStack;
// 		AssembleStove1(para,templist,tstack,i);
// 		flag=false;
//  		if(tstack->SumWidth()>3800||tstack->SumWeight()>80)
//  		{
// 			if(tstack->coil[0].m_nThick<=0.65&&(tstack->coil[0].PRI>6||tstack->coil[0].m_strstate!="0")&&Yuliunum1<10)//此处暂定预留优先级大于6
// 			{
// 				tstack->SetOrder();
// 				int minus;
// 	            if (tstack->coil[0].m_strProductDate=="00000000")
// 				{
// 		            minus=0;
// 				}
// 	            else
// 				{
// 		            minus=tstack->coil[0].TimeDif(tstack->coil[0].m_strProductDate,DATA);
// 				}
// 				if(tstack->coil[0].m_strstate=="0"&&tstack->coil[0].m_nThick>0.65&&tstack->coil[0].m_nThick<1.05&&tstack->coil[0].PRI>8&&(0-minus)<=5&&(atoi(tstack->coil[0].m_strCurve)==1||atoi(tstack->coil[0].m_strCurve)==2))//此处暂定预留优先级大于8
// 				{
// 					COb *pob=new COb(tstack->coil[0]);
// //					int index=list->FindCoil(tstack->coil[0].m_strCoilNum,NULL);
// //					list->GetObject(index)->IsYuliu=true;
// 					int index=pDoc->m_pMylist->FindCoil(tstack->coil[0].m_strCoilNum,NULL);
// 					pob->SetPRI(pDoc->isPRI);//9.28lyn
// 					if ((pob->PRI>=50)||(pob->TimeDif(DATA,pob->m_strProductDate)<=10))
// 					{
// 						pDoc->m_pMylist->GetObject(index)->SetLeave(true);
// 						//					list->Del(index);
// 						//					Remainlist->AddItem(pob);
// 						pob->SetLeave(true);
// 						pDoc->m_pQueryList->AddItem(pob);
// 						Yuliunum1++;
// 						flag=true;
// 						YuliuNumCoil+=tstack->coil[0].m_strCoilNum;
// 						YuliuStacklist.AddTail(*tstack);
// 					}
// 				}
// 			}
// 			else if((tstack->coil[0].m_strOutmark=="DT3480D1"||tstack->coil[0].m_strOutmark=="DU3541D1")&&tstack->coil[0].PRI>6&&Yuliunum2<10)
// 			{
// 				for(int c=0;c<XN;c++)
// 				{
// 					if(tstack->coil[c].m_nOuter!=0)
// 					{
// 						if(tstack->coil[c].m_nThick>1.5&&tstack->coil[c].PRI>8&&tstack->coil[c].m_strstate=="0")
// 						{
// 							int minus;
// 	                        if (tstack->coil[c].m_strProductDate=="00000000")
// 							{
// 		                        minus=0;
// 							}
// 	                        else
// 							{
// 		                         minus=tstack->coil[c].TimeDif(tstack->coil[c].m_strProductDate,DATA);
// 							}
// 							if((0-minus)<=5)
// 							{
// 								COb *pob=new COb(tstack->coil[c]);
// 						        int index=pDoc->m_pMylist->FindCoil(tstack->coil[c].m_strCoilNum,NULL);
// 							    pob->SetPRI(pDoc->isPRI);//9.28lyn
// 								if ((pob->PRI>=50)||(pob->TimeDif(DATA,pob->m_strProductDate)<=10))
// 								{
// 									pDoc->m_pMylist->GetObject(index)->SetLeave(true);
// 									//						        list->Del(index);
// 									//						        Remainlist->AddItem(pob);
// 									pob->SetLeave(true);
// 									pDoc->m_pQueryList->AddItem(pob);
// 									Yuliunum2++;
// 									flag=true;
// 									YuliuNumCoil+=tstack->coil[c].m_strCoilNum;
// 									YuliuStacklist.AddTail(*tstack);
// 								}
// 							}
// 							
// 						}
// 					}
// 				}
// 			}
// 			else if((tstack->coil[0].m_strCurve=="65"||atoi(tstack->coil[0].m_strCurve)==5)&&tstack->coil[0].m_nWidth>1600&&tstack->coil[0].PRI>6&&Yuliunum3<10)
// 			{
// 				for(int c=0;c<XN;c++)
// 				{
// 					if(tstack->coil[c].m_strstate=="0"&&tstack->coil[c].m_nOuter!=0&&(tstack->coil[c].m_strCurve=="64"||atoi(tstack->coil[c].m_strCurve)==4)&&(tstack->coil[c].m_nWidth<1300)&&(atoi(tstack->coil[c].m_strOutmark.Mid(2,1))<=2)&&tstack->coil[c].PRI>8)
// 					{
// 						int minus;
// 	                    if (tstack->coil[c].m_strProductDate=="00000000")
// 						{
// 		                    minus=0;
// 						}
// 	                    else
// 						{
// 		                     minus=tstack->coil[c].TimeDif(tstack->coil[c].m_strProductDate,DATA);
// 						}
// 						if((0-minus)<=5)
// 						{
// 							COb *pob=new COb(tstack->coil[c]);
// 						    int index=pDoc->m_pMylist->FindCoil(tstack->coil[c].m_strCoilNum,NULL);
// 						    pob->SetPRI(pDoc->isPRI);//9.28lyn
// 							if ((pob->PRI>=50)||(pob->TimeDif(DATA,pob->m_strProductDate)<=4))
// 							{
// 								pDoc->m_pMylist->GetObject(index)->SetLeave(true);
// 								//						    list->Del(index);
// 								//						    Remainlist->AddItem(pob);
// 								pob->SetLeave(true);
// 								pDoc->m_pQueryList->AddItem(pob);
// 								Yuliunum3++;
// 								flag=true;
// 								YuliuNumCoil+=tstack->coil[c].m_strCoilNum;
// 								YuliuStacklist.AddTail(*tstack);
// 							}
// 							
// 						}
// 						
// 					}
// 				}
// 			}
// 			if(flag)
// 			{
// 				for(int c=0;c<XN;c++)
// 				{
// 				    if(tstack->coil[c].m_nOuter!=0)
// 					{
// 				        int nIndex=templist->FindCoil(tstack->coil[c].m_strCoilNum,&tstack->coil[c]);
// 					    templist->GetObject(nIndex)->Isused=true;
// 					}
// 				}
// 			}
// 		    delete tstack;
// 		}
// 	}
//     pDoc->isYuliu=true;
// 	while(templist->GetTotal()!=0)
// 	{
// 		delete templist->GetObject(templist->GetTotal()-1);
// 		templist->Del(templist->GetTotal()-1);
// 	}
// 	FILE *fp1;
//     if((fp1=fopen("预留.txt","wt+"))==NULL)
// 	{
// 		printf("Cannot open file strike any key exit!");
// 		exit(1);
// 	}
// 	loop=YuliuStacklist.GetCount();
// 	for(int m=0;m<loop;m++)
// 	{
//         CStack ts=YuliuStacklist.GetAt(YuliuStacklist.FindIndex(m));
// 		for(int j=0;j<XN;j++)
// 		{
// 			if(ts.coil[j].m_nOuter!=0)
// 				fprintf(fp1,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,ts.coil[j].PRI);
// 		}
// // 		COb temp=Remainlist->GetObject(m);
// // 		fprintf(fp1,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",temp.m_nStoveNum,temp.m_strCoilNum,temp.m_nThick,temp.m_nWeight,temp.m_nWidth,temp.m_strCurve,temp.m_strTrademark,temp.m_strOutmark,temp.m_strOrderNum,temp.m_nOuter,temp.m_nStuffGroup,temp.m_nSupplNum,temp.m_strDate,temp.m_strDegree,temp.PRI);
//  		fprintf(fp1,"\n");
// 	}
// 	fclose(fp1);
// 	YuliuStacklist.RemoveAll();
}



BOOL CMakeStack::CheckWidth(CStack ts)
{
 /*   if(ts.SumWeight()>94||ts.SumWidth()>4500)
		return true;
	else
	{
		for(int i=0;i<XN;i++)
		{
			if(ts.coil[i].m_strstate=="1")
				return false;
			else if(ts.coil[i].m_nWidth<=1120&&ts.coil[i].m_nOuter!=0)
			{
				bool monthend=false; //判断是否是月末合同
				if(ts.coil[i].m_strDate.Mid(4,2)=="01"||ts.coil[i].m_strDate.Mid(4,2)=="03"||ts.coil[i].m_strDate.Mid(4,2)=="05"||ts.coil[i].m_strDate.Mid(4,2)=="07"||ts.coil[i].m_strDate.Mid(4,2)=="08"||ts.coil[i].m_strDate.Mid(4,2)=="10"||ts.coil[i].m_strDate.Mid(4,2)=="12")
				{
					if(ts.coil[i].m_strDate.Mid(6,2)=="31")
						monthend=true;
				}
				else
				{
					if(ts.coil[i].m_strDate.Mid(6,2)=="30")
						monthend=true;
				}
				int A=ts.coil[i].TimeDif(ts.coil[i].m_strDate,DATA);
				if((ts.coil[i].m_strOrderNum.Mid(1,1)>="a"&&ts.coil[i].m_strOrderNum.Mid(1,1)<="z")||(ts.coil[i].m_strOrderNum.Mid(1,1)>="A"&&ts.coil[i].m_strOrderNum.Mid(1,1)<="Z"))
				{
					if(A>10||A<0)
						return false;
					else if(atoi(ts.coil[i].m_strOutmark.Mid(2,1))>2&&ts.SumWeight()<70&&ts.SumWidth()<3900)
						return false;
				}
				else if(monthend==true)
				{
					if(ts.coil[i].m_strDegree=="4")
					{
						if(A>10||A<0)
						    return false;
					    else if(atoi(ts.coil[i].m_strOutmark.Mid(2,1))>2&&ts.SumWeight()<70&&ts.SumWidth()<3900)
						    return false;
					}
					else
					{
						if(A>8||A<0)
					    	return false;
				    	else if(atoi(ts.coil[i].m_strOutmark.Mid(2,1))>2&&ts.SumWeight()<70&&ts.SumWidth()<3900)
				    		return false;
					}
				}
				else
				{
					if(A>8||A<0)
					   	return false;
				    else if(atoi(ts.coil[i].m_strOutmark.Mid(2,1))>2&&ts.SumWeight()<70&&ts.SumWidth()<3900)
				    	return false;
				}
			}
		}
		return true;
	}*/
	return true;
}

void CMakeStack::AssembleStove1(int *para, CMyList *coillist, CStack *tack, int nn)
{
		bool a=false;
	bool b=false;
	bool c=false;
	bool d=false;
	bool adopt=false;
	int e=0;                  //装入板卷的总高度
	int f=4700;               //炉子的总高度
	int j=0;                  //垛中板卷的个数
//	bool IsNumed=false;
	
	/******设置聚类中心*******/
    COb *pCoil=coillist->GetObject(nn);
	tack->coil[0]=*pCoil;
	tack->Coilnum=pCoil->m_strCoilNum;
	j++;
	tack->Coil_Num++;
// 	if (pCoil->m_strCoilNum=="108178420"||pCoil->m_strCoilNum=="107989400"||pCoil->m_strCoilNum=="108011500"||pCoil->m_strCoilNum=="108178500")//测试
// 	{
// 		int a=0;
// 	}
	if (pCoil->m_strCoilNum=="113085500")//||pCoil->m_strCoilNum=="111690200"||pCoil->m_strCoilNum=="111709400")
	{
		int b=0;
	}
	if(tack->coil[0].IsLeave()==true||tack->coil[0].Isused==true)
		return;
	if(FulHnum>=12&&stage==1)
	{
		if(atoi(tack->coil[0].m_strCurve)>40)
			return;
	}
	if(NHWeight>=3000&&stage==1)
	{
		if(atoi(tack->coil[0].m_strCurve)<40)
			return;
	}

	int loop=coillist->GetTotal();  //循环次数
	for(int k=0;k<loop;k++)
	{
		COb *pCoil=coillist->GetObject(k);
		pCoil->AdoptSign=false;     //是否被排进计划的标志位
		if(j==0)
		{
			tack->coil[0]=*pCoil;
			tack->Coilnum=pCoil->m_strCoilNum;
			j++;
			tack->Coil_Num++;
		}
		else if(j>0&&k!=nn&&pCoil->Isused==false)        //判断是否可以与中心板卷匹配
		{
			a=tack->CurveMatch(tack->coil[0],*pCoil,0,5); //退火曲线匹配
			b=tack->ThickMatch(pCoil,6);                    //厚度匹配
			c=tack->Specmark(tack->coil[0],*pCoil);       //特殊出钢记号匹配
			d=!pCoil->IsLeave();
			d=true;
			if(a&&b&&c&&d&&pCoil->Isused==false)                                   //完全匹配
			{
				m_palgstacklist->AddItem(pCoil);
			}
			else if(tack->MixMatch(*pCoil,0)&&(pCoil->IsMix()!=true)&&d&&pCoil->Isused==false)             //特殊搭配
				m_palgstacklist->AddItem(pCoil);
		}
	}
	if(atoi(tack->coil[0].m_strCurve)<40)                 //判断炉子类型
		tack->furnace.Fur_type="NH";
	else
		tack->furnace.Fur_type="HH";
	
	/***************************************/
/*	FILE *fp;
    if((fp=fopen("my.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n\n",tack->coil[0].m_strCoilNum,tack->coil[0].m_nThick,tack->coil[0].m_nWeight,tack->coil[0].m_nWidth,tack->coil[0].m_strCurve,tack->coil[0].m_strTrademark,tack->coil[0].m_strOutmark,tack->coil[0].m_strOrderNum,tack->coil[0].m_nOuter,tack->coil[0].m_nStuffGroup,tack->coil[0].m_nSupplNum,tack->coil[0].m_strDate,tack->coil[0].m_strDegree);
	for(int m=0;m<m_palgstacklist->GetTotal();m++)
	{
		COb* pCoil=m_palgstacklist->GetObject(m);
		fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n",pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree);
	}
	fclose(fp);*/
	/**************************************/
	SetPRINUM(m_palgstacklist);                          //设置优先级
//	MakeOrder(m_palgstacklist,pob);                      //按照优先级排序


	FILE *fp;
    if((fp=fopen("my.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n\n",tack->coil[0].m_strCoilNum,tack->coil[0].m_nThick,tack->coil[0].m_nWeight,tack->coil[0].m_nWidth,tack->coil[0].m_strCurve,tack->coil[0].m_strTrademark,tack->coil[0].m_strOutmark,tack->coil[0].m_strOrderNum,tack->coil[0].m_nOuter,tack->coil[0].m_nStuffGroup,tack->coil[0].m_nSupplNum,tack->coil[0].m_strDate,tack->coil[0].m_strDegree);
	for(int m=0;m<m_palgstacklist->GetTotal();m++)
	{
		COb* pCoil=m_palgstacklist->GetObject(m);
		fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n",pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree);
	}
 	fclose(fp);

	int WidSta=4700;
	int loop1=m_palgstacklist->GetTotal();               //循环次数
	if(loop1!=0)
	{
		COb* pCoil;
		for(int m=0;m<loop1;m++)
		{
			if(tack->coil[0].m_nWidth>1288)
			{
				int num=1515-tack->coil[0].m_nWidth;
			    MakeOrderSeclist1(m_palgstacklist,num,tack,1);
			    for(int i=m;i<m_pseclist->GetTotal();i++)
				{
					SelectOrder(m_pseclist,i,num,1);
				    pCoil = m_pseclist->GetObject(i);
				    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				    e=tack->SumWidth()+pCoil->m_nWidth+70;
				    b=tack->ThickMatch(pCoil,5);
				    d=tack->OuterMatch(pCoil,5);
				    if(a&&b&&d&&(e<f)&&adopt)
					{
					    tack->coil[j] = *pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    j++;
					    tack->Coil_Num++;
					    break;
					}
				    else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
					{
					    tack->coil[j]=*pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    j++;
					    tack->Coil_Num++;
					    break;
					}
				
				}
			}
			else
			{
				int num=1122-tack->coil[0].m_nWidth;
			    MakeOrderSeclist1(m_palgstacklist,num,tack,4);
			    for(int i=m;i<m_pseclist->GetTotal();i++)
				{
					SelectOrder(m_pseclist,i,num,4);
				    pCoil = m_pseclist->GetObject(i);
				    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				    a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				    e=tack->SumWidth()+pCoil->m_nWidth+70;
				    b=tack->ThickMatch(pCoil,5);
				    d=tack->OuterMatch(pCoil,5);
				    if(a&&b&&d&&(e<f)&&adopt)
					{
					    tack->coil[j] = *pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    pCoil->AdoptSign;
					    j++;
					    tack->Coil_Num++;
					    break;
					}
				    else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
					{
					    tack->coil[j]=*pCoil;
					    coillist->GetObject(pCoil->num)->AdoptSign=true;
					    j++;
					    tack->Coil_Num++;
					    break;
					}
				
				}
			}
		    if(j>1)
			{
			    WidSta=tack->SumWidth();
			    if(WidSta<2830)
				{
					int flag=0;
				    MakeOrderSeclist1(m_palgstacklist,WidSta,tack,3);
				    for(int i=0;i<loop1;i++)
					{
						if(flag!=0)
							SelectOrder(m_pseclist,i,WidSta,2);
						else
						    SelectOrder(m_pseclist,i,WidSta,3);
				        pCoil = m_pseclist->GetObject(i);
					    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				        a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				        e=tack->SumWidth()+pCoil->m_nWidth+70;
				        b=tack->ThickMatch(pCoil,5);
				        d=tack->OuterMatch(pCoil,5);
				        if(a&&b&&d&&(e<f)&&adopt)
						{
					        tack->coil[j] = *pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
							flag=true;
						}
				        else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
						{
					        tack->coil[j]=*pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
							flag=true;
						}
						if(tack->SumWidth()>3800&&tack->SumWeight()<4400)
							flag++;
					    if(j>3||tack->SumWidth()>4400)
						    break;
					}
				}
			    else
				{
				    MakeOrderSeclist1(m_palgstacklist,WidSta,tack,2);
     /*				FILE *fp;
                    if((fp=fopen("my.txt","wt+"))==NULL)
					{
		                printf("Cannot open file strike any key exit!");
		                exit(1);
					}
	                fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	\n\n",tack->coil[0].m_strCoilNum,tack->coil[0].m_nThick,tack->coil[0].m_nWeight,tack->coil[0].m_nWidth,tack->coil[0].m_strCurve,tack->coil[0].m_strTrademark,tack->coil[0].m_strOutmark,tack->coil[0].m_strOrderNum,tack->coil[0].m_nOuter,tack->coil[0].m_nStuffGroup,tack->coil[0].m_nSupplNum,tack->coil[0].m_strDate,tack->coil[0].m_strDegree);
	                for(int m=0;m<m_pseclist->GetTotal();m++)
					{
		                COb* pCoil=m_pseclist->GetObject(m);
		                fprintf(fp,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",pCoil->m_strCoilNum,pCoil->m_nThick,pCoil->m_nWeight,pCoil->m_nWidth,pCoil->m_strCurve,pCoil->m_strTrademark,pCoil->m_strOutmark,pCoil->m_strOrderNum,pCoil->m_nOuter,pCoil->m_nStuffGroup,pCoil->m_nSupplNum,pCoil->m_strDate,pCoil->m_strDegree,pCoil->PRINUM);
					}
	                fclose(fp);*/
				    for(int i=0;i<loop1;i++)
					{
						SelectOrder(m_pseclist,i,WidSta,2);
				        pCoil = m_pseclist->GetObject(i);
					    adopt=!(coillist->GetObject(pCoil->num)->AdoptSign);
				        a=tack->CurveMatch(tack->coil[0],*pCoil,1,5);
				        e=tack->SumWidth()+pCoil->m_nWidth+70;
				        b=tack->ThickMatch(pCoil,5);
				        d=tack->OuterMatch(pCoil,5);
				        if(a&&b&&d&&(e<f)&&adopt)
						{
					        tack->coil[j] = *pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
						}
				        else if(tack->MixMatch(*pCoil,1)&&adopt&&(e<f))
						{
					        tack->coil[j]=*pCoil;
						    coillist->GetObject(pCoil->num)->AdoptSign=true;
					        j++;
						    tack->Coil_Num++;
						}
					    if(j>3||tack->SumWidth()>4400)
						    break;
					}
				}
			}
			
		    if((tack->Coil_Num>2&&deadline==false)||(tack->Coil_Num>2&&tack->coil[0].PRI<30&&deadline==false)||(tack->SumWeight()>70&&tack->Coil_Num>2)||(tack->SumWidth()>4550))
			    break;
		    else
			{
			    j=1;
			    tack->Coil_Num=1;
			    for(int i=1;i<XN;i++)
				{
				    if(tack->coil[i].m_nOuter!=0)
					{
					    coillist->GetObject(tack->coil[i].num)->AdoptSign=false;
					    DelCoil(&tack->coil[i]);
					}
				}
			}
		}
	}
	int HHnum=0;

			for(int i=0;i<XN;i++)
			{
				if(tack->coil[i].m_nThick<0.65&&tack->coil[i].m_nThick!=0)
				{
					tack->thicksign=true;
				}
				if(atoi(tack->coil[i].m_strCurve)>60)
					HHnum++;
			}
			if(HHnum>0)
				tack->furnace.Fur_type="HH";
			else
				tack->furnace.Fur_type="NH";
			for(int i=0;i<XN;i++)
			{
				if(tack->coil[i].m_nOuter>2050)
				{
					tack->outersign=true;
					break;
				}
			}
			while(m_palgstacklist->GetTotal()!=0)
			{
				m_palgstacklist->Del(m_palgstacklist->GetTotal()-1);
                m_pseclist->Del(m_pseclist->GetTotal()-1);
			}
}

void CMakeStack::MakeOrderSeclist1(CMyList *list, int num, CStack *tack, int type)
{
	int i;
	CMyList &s_list=*list;
	while(m_pseclist->GetTotal()!=0)
	{
		m_pseclist->Del(m_pseclist->GetTotal()-1);
	}
	int *flag;
	flag=new int[list->GetTotal()];
	for(int k=0;k<list->GetTotal();k++)
	{
		flag[k]=0;
	}
	for(i=0;i<list->GetTotal();i++)
	{
		if(s_list[i].m_nstate==1)
		{
			COb *ppOb=&s_list[i];
			m_pseclist->AddItem(ppOb);
			flag[i]=1;
		}
	}
	if(atoi(tack->coil[0].m_strCurve)==1||atoi(tack->coil[0].m_strCurve)==2)
	{
		for(i=0;i<list->GetTotal();i++)
		{
			if(s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")
			{
				COb *ppOb=&s_list[i];
				m_pseclist->AddItem(ppOb);
				flag[i]=1;
			}
		}
	}
	//此处拥有提到的退火曲线号的板卷厚度在1.1-1.6之间的应该尽量排在一起
	if ((atoi(tack->coil[0].m_strCurve)==1||atoi(tack->coil[0].m_strCurve)==2||atoi(tack->coil[0].m_strCurve)==23||atoi(tack->coil[0].m_strCurve)==4||atoi(tack->coil[0].m_strCurve)==62||atoi(tack->coil[0].m_strCurve)==61||atoi(tack->coil[0].m_strCurve)==63||atoi(tack->coil[0].m_strCurve)==64)&&tack->coil[0].m_nThick>1.1&&tack->coil[0].m_nThick<1.6)
	{
		for (i=0;i<list->GetTotal();i++)
		{
			if (s_list[i].m_nThick>1.1&&s_list[i].m_nThick<1.6)
			{
				COb *ppOb=&s_list[i];
				m_pseclist->AddItem(ppOb);
				flag[i]=1; 
			}
		}
	}
	for(i=0;i<list->GetTotal();i++)
		{
		     if(flag[i]!=1)
			 {
				 COb *ppOb=&s_list[i];
                  m_pseclist->AddItem(ppOb);
			 }
		}
/*	if(tack->coil[0].m_strCurve=="11"||tack->coil[0].m_strCurve=="12")
	{
		for(int i=0;i<list->GetTotal();i++)
		{
			if(s_list[i].m_strCurve=="11"||s_list[i].m_strCurve=="12")
			{
				COb *ppOb=&s_list[i];
				m_pseclist->AddItem(ppOb);
				flag[i]=1;
			}
		}
	}*/
	for(i=0;i<list->GetTotal();i++)
 	{
 	     if(flag[i]!=1)
 		 {
 			 COb *ppOb=&s_list[i];
             m_pseclist->AddItem(ppOb);
 		 }
 	}
	int index=0;
	int Wminus=0;
	int numin=m_pseclist->GetTotal();
	int numout=numin;
	if(numin>=1000)
		numout=numin/10;
	if(type==1)
	{
		for(i=0;i<1;i++)
		{
		    index=i;
		    Wminus=abs(1515-m_pseclist->GetObject(i)->m_nWidth+num);
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(abs(1515-pob->m_nWidth+num)<Wminus)
				{
			     	index=j;
			    	Wminus=abs(1515-pob->m_nWidth+num);
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}

	}
	else if(type==2)
	{
		for(i=0;i<1;i++)
		{
		    index=i;
		    Wminus=abs(4700-num-70-m_pseclist->GetObject(i)->m_nWidth);
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(abs(4700-num-70-pob->m_nWidth)<Wminus)
				{
			     	index=j;
			    	Wminus=abs(4700-num-70-pob->m_nWidth);
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}
	}
	else if(type==3)
	{
		for(i=0;i<1;i++)
		{
		    index=i;
		    Wminus=abs((4700-num-140)/2-m_pseclist->GetObject(i)->m_nWidth);
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(abs((4700-num-140)/2-pob->m_nWidth)<Wminus)
				{
			     	index=j;
			    	Wminus=abs((4700-num-140)/2-pob->m_nWidth);
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}
	}
	else if(type==4)
	{
		for(i=0;i<1;i++)
		{
		    index=i;
		    Wminus=abs(1125-m_pseclist->GetObject(i)->m_nWidth+num);
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(abs(1125-pob->m_nWidth+num)<Wminus)
				{
			     	index=j;
			    	Wminus=abs(1125-pob->m_nWidth+num);
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}

	}
	
	delete []flag;
}

void CMakeStack::SelectOrder(CMyList *list, int loop,int num ,int type)
{
	int i;
	int index=0;
	int Wminus=0;
	int numin=m_pseclist->GetTotal();
	int numout=numin;
	if(numin>=1000)
		numout=numin/10;
	if(type==1)
	{
		for(i=loop;i<=loop;i++)
		{
		    index=i;
		    Wminus=abs(1515-m_pseclist->GetObject(i)->m_nWidth+num);
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(abs(1515-pob->m_nWidth+num)<Wminus)
				{
			     	index=j;
			    	Wminus=abs(1515-pob->m_nWidth+num);
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}

	}
	else if(type==2)
	{
		for(i=loop;i<=loop;i++)
		{
		    index=i;
		    Wminus=4700-num-70-m_pseclist->GetObject(i)->m_nWidth;
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(4700-num-70-pob->m_nWidth<Wminus&&4700-num-70-pob->m_nWidth>0)
				{
			     	index=j;
			    	Wminus=4700-num-70-pob->m_nWidth;
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}
	}
	else if(type==3)
	{
		for(i=loop;i<=loop;i++)
		{
		    index=i;
		    Wminus=abs((4700-num-140)/2-m_pseclist->GetObject(i)->m_nWidth);
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(abs((4700-num-140)/2-pob->m_nWidth)<Wminus)
				{
			     	index=j;
			    	Wminus=abs((4700-num-140)/2-pob->m_nWidth);
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}
	}
	else if(type==4)
	{
		for(i=loop;i<=loop;i++)
		{
		    index=i;
		    Wminus=abs(1122-m_pseclist->GetObject(i)->m_nWidth+num);
		    for(int j=i;j<numin;j++)
			{
			    COb *pob=m_pseclist->GetObject(j);
			    if(abs(1122-pob->m_nWidth+num)<Wminus)
				{
			     	index=j;
			    	Wminus=abs(1122-pob->m_nWidth+num);
				}
			}
		    if(index!=i)
			{
			    m_pseclist->Move(index,i);
			}
		}

	}
}

bool CMakeStack::CheckYuliu(CStack ts)
{
	int Yuliunum=0;
	int baocai=0;
	bool Yuliunum1=false;
	bool Yuliunum2=false;
	bool Yuliunum3=false;
	bool Baocaiflag=false;
	for(int i=0;i<XN;i++)
	{
		if(ts.coil[i].m_nOuter!=0)
		{
			if(ts.coil[i].IsLeave()==true)
				Yuliunum++;
			if(ts.coil[i].m_strDegree=="1")
				baocai++;
			if((ts.coil[i].m_strCurve=="11"||ts.coil[i].m_strCurve=="12"||ts.coil[i].m_strCurve=="13")&&ts.coil[i].m_nThick<0.65)
				Yuliunum1=true;
			if(ts.coil[i].m_strOutmark=="DT3480D1"||ts.coil[i].m_strOutmark=="DU3541D1")
				Yuliunum2=true;
			if((ts.coil[i].m_strCurve=="65"||atoi(ts.coil[i].m_strCurve)==5)&&ts.coil[i].m_nWidth>1600)
				Yuliunum3=true;
			if(ts.coil[i].m_strCurve=="11"||ts.coil[i].m_strCurve=="12"||ts.coil[i].m_strCurve=="13"||ts.coil[i].m_strCurve=="34"||ts.coil[i].m_strCurve=="35"||ts.coil[i].m_strCurve=="36"||ts.coil[i].m_strCurve=="66"||ts.coil[i].m_strCurve=="67"||ts.coil[i].m_strCurve=="68")
				Baocaiflag=true;
		}
	}
	if(baocai==0)
	{
		if(Yuliunum==0)
		    return true;
	    else if(Yuliunum1==true||Yuliunum2==true||Yuliunum3==true)
		    return true;
	    else
		    return false;
	}
	else if(baocai==1)
	{
		if(Baocaiflag==false)
			return false;
		else
		    return true;
	}
}

float CMakeStack::Heuristic(int *para, CMyList *coillist,CList<CStack,CStack> &ListS)
{
	float total=0;
	CStack *tstack;
	int counter=0;  //计数器
	int Long=para[5]*(para[1]+para[2]+para[3]+para[4])/100;    //para[5]:DDQ比
	int Short=(para[1]+para[2]+para[3]+para[4])-Long;
//	AssembleEB(para,coillist,ListS,Short,Long);
	bool flag;
	int HHNeedToMove=0;   //由于优先级大需要被换出的个数
	int total_num=coillist->GetTotal();
	for(int m=0;m<total_num;m++)
	{
		coillist->GetObject(m)->num=m;
	}
	for (int i=0;i<total_num;i++)
	{
		tstack=new CStack;

	}
	return total;
}
