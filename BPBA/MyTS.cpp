// MyTS.cpp: implementation of the CMyTS class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MyTS.h"
#include "math.h"
//#include "MainFrm.h"
#include "MakeStack.h"

#include "Ob.h"
#include "Stack.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMyTS::CMyTS()
{
//	Change=new TempCoil[6000];
	tabuindex=0;
	Uncoil=new CMyList;
	VDS_Uncoil=new CMyList;
	ListIndex=0;
	BestC.minus=0;
	Urgennum=0;
//	for(int i=0;i<60;i++)
//	DATA="20050508";
//	CC4App *C4=(CC4App *)AfxGetApp();
// 	 char buffer[20];
// 	CTime nTime=CTime::GetCurrentTime();
// 	DATA=itoa(nTime.GetYear(),buffer,10);
// 	if(nTime.GetMonth()>=10)
// 	    DATA+=itoa(nTime.GetMonth(),buffer,10);
// 	else
// 	{
// 		DATA+="0";
// 		DATA+=itoa(nTime.GetMonth(),buffer,10);
// 	}
// 	if(nTime.GetDay()>=10)
// 		DATA+=itoa(nTime.GetDay(),buffer,10);
// 	else
// 	{
// 		DATA+="0";
// 			DATA+=itoa(nTime.GetDay(),buffer,10);
// 	}
	
	 selectnum=0;
 
    maxtolerance=0;
	node_num=0;
	mini_cost=-100000;
	mini_index=0;
}

CMyTS::~CMyTS()
{
	while(Uncoil->GetTotal()!=0)
	{
		delete Uncoil->GetObject(Uncoil->GetTotal()-1);
		Uncoil->Del(Uncoil->GetTotal()-1);
	}
	delete Uncoil;
	while(VDS_Uncoil->GetTotal()!=0)
	{
		delete VDS_Uncoil->GetObject(VDS_Uncoil->GetTotal()-1);
		VDS_Uncoil->Del(VDS_Uncoil->GetTotal()-1);
	}
	mylist.RemoveAll();
	delete VDS_Uncoil;
	delete []Change;
	delete []Mid_Change;
	delete []Ttemp;
	delete []VDS_Change;
}

void CMyTS::MainT(COb *pob,CList<COb,COb> &list1,CList<COb,COb> &list2,CList<CStack,CStack> &list3,int *parameter,clock_t starttime,int dream,FILE* ffp)
{
	Para C4;
	DATA=C4.DATA[dream];
	Total=list1.GetCount()+list2.GetCount();
	float current=GetObj(list3);
	printf("\n初始解的值为:%f\n\n:",current);
	int num=0;
	int best;
	Change=new TempCoil[6000];
	Mid_Change=new TempCoil[6000];
	Ttemp=new TempCoil[6000];
	VDS_Change= new TempCoil[5];
	CMakeStack Make;

	FILE *fp;
	if((fp=fopen("1.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	
	Initial(list2,list3);
	int my=0;
	int cycle=0;
	while(1)
	{
		/**************************已排未排二换一*******************************************/
		/////////////////////////////////////////////////////////////////////////////////////
		is_update=false;
			cycle++;
			is_update=false;
			num=Swap2(list2,Change);//已排未排两两交换
	    	if(num!=0)
			{
		        UpdateTabu(2);
		        Writetemp(list2,2,fp);
		        ListIndex++;
			}

			num=Swap1(list2,Change);
		    int bn=0;
			/********************保存mylist********************/
 	        InSerachList.RemoveAll();
 	        int loop=mylist.GetCount();
 	        for(int i=0;i<loop;i++)
 			{
 		        CStack ts=mylist.GetAt(mylist.FindIndex(i));
 		        InSerachList.AddTail(ts);
 			}
		    while(num==0)
			{
			    Swap3(bn);
			    num=Swap1(list2,Change);
			    if(bn>=6)
				    break;
			    bn++;
			}
			if(num!=0)
			{
		        best=GetBest(Change,num);
		        check(best,num,1,fp);
		        UpdateTabu(1);
		        Writetemp(list2,1,fp);
		        ListIndex++;
			}
			else
			{
 				ReSetmylist();
//				SwapTS();
			}

			if(is_update)
			{
				maxtolerance=0;
				my=0;
			}
			else
			{
				maxtolerance++;
				my++;
			}
//			SwapTS();
	
/*		if(my>20)
		{
			is_update=false;
			Transition(pob,parameter[0]);
			VDS(Uncoil);
			if(is_update)
			{
				maxtolerance=0;
				my=0;
			}
			else
			{
				my=0;
			}
		}*/
		if (maxtolerance>=40||cycle>=200)//||((double)(clock()-starttime)/1000>=180)
			break;
		printf("为改进次数:%d\n",maxtolerance);
		cycle++;
	}
//	Transition(pob,parameter[0]);
	Write(pob,list1,list2,list3,parameter,ffp);
 	fprintf(fp,"%f",(float)(clock()-starttime)/1000);
	fprintf(ffp,"算法运行时间：%f",(float)(clock()-starttime)/1000);
	fclose(fp);
}

int CMyTS::Swap1(CList<COb,COb> &list2,TempCoil *Change) //未排已排板卷二换一
{
	int loop=mylist.GetCount();
	POSITION pos=mylist.GetHeadPosition();
	float InitiObj=GetObj(mylist);
	CStack temp;
	CStack *virstack;
	int mm=0;
	while(Change[mm].Coilnum[0]!=""&&mm<6000)
	{
		Change[mm].Coilnum[0]="";
		Change[mm].Coilnum[1]="";
		Change[mm].Coilnum[2]="";
		Change[mm].minus=0;
		Change[mm].Obj=0;
		mm++;
		if(mm>=6000)
			break;
	}
	bool curve=false;
	bool thick=false;
	bool Outer=false;
	int counter=0;
	for(int i=0;i<loop;i++)
	{
		temp=mylist.GetNext(pos);
		if(temp.Coil_Num==4||temp.furnace.Fur_type=="EBB"||temp.furnace.Fur_type=="EBS")
			continue;
		temp.SetOrder();
		virstack=new CStack;
		for(int l=0;l<4;l++)
		{
			if(temp.coil[l].m_nOuter!=0)
				virstack->coil[l]=temp.coil[l];
		}
		virstack->furnace=temp.furnace;
		virstack->outersign=temp.outersign;
		Getlist(Uncoil,temp);
	    for(int j=0;j<4;j++)
		{
			if(counter>=6000)
				break;
			if(temp.coil[j].m_nOuter!=0)
			{
				for(int m=0;m<templist.GetTotal();m++)
				{
					if(counter>=6000)
						break;
					for(int n=m;n<templist.GetTotal();n++)
					{
						if(((temp.SumWidth()-temp.coil[j].m_nWidth+70+templist.GetObject(m)->m_nWidth+templist.GetObject(n)->m_nWidth)<4700)&&(templist.GetObject(n)->m_strCoilNum!=templist.GetObject(m)->m_strCoilNum))//&&(temp.coil[j].PRI>=templist.GetObject(m)->PRI||temp.coil[j].PRI>=templist.GetObject(n)->PRI||temp.coil[j].PRI>=20)
						{
							if(counter>=6000)
									break;
							virstack->coil[j]=templist.GetObject(m);
							virstack->coil[3]=templist.GetObject(n);
							virstack->furnace=temp.furnace;
							if(CheckMatch(*virstack))//&&CheckYuliu(*virstack)&&!templist.GetObject(n)->IsLeave()
							{
							    Change[counter].Coilnum[0]=temp.coil[j].m_strCoilNum;
							    Change[counter].Coilnum[1]=templist.GetObject(m)->m_strCoilNum;
								Change[counter].Coilnum[2]=templist.GetObject(n)->m_strCoilNum;
							    Change[counter].Obj=InitiObj+GetC1(temp)+GetC2(temp)-GetOther(temp)-GetC1(*virstack)-GetC2(*virstack)+GetOther(*virstack);
//								cout<<"第"<<counter<<"个交换:"<<Change[counter].Coilnum[0]<<"  "<<Change[counter].Coilnum[1]<<"  "<<Change[counter].Coilnum[2]<<"  "<<Change[counter].Obj<<endl;
							    counter++;
								virstack->coil[j]=temp.coil[j];
								
							}
							else
							{
								virstack->coil[j]=temp.coil[j];
//								virstack->coil[3]=NULL;
							}
						}
					}//二换一的内层
				}//可以交换的板卷进行二换一,外层
			}
		}//针对炉子中的每个板卷进行交换
		delete virstack;
	}//对应最外层循环,针对每个炉子进行交换
	return counter;
}

void CMyTS::Getlist(CMyList *ulist,CStack ts) //获得可以放在某一炉子中的板卷链表
{
	int index=templist.GetTotal();
	while(templist.GetTotal()!=0)
	{
//		templist.Del(templist.GetTotal()-1);
		delete templist.GetObject(index-1);
		templist.Del(templist.GetTotal()-1);
		index--;
	}

	int loop=ulist->GetTotal();
	bool curve=false;
	bool thick=false;
	bool markflag=false;
	COb tempcoil;
	for(int i=0;i<loop;i++)
	{
		tempcoil=ulist->GetObject(i);
// 		if(tempcoil.m_strCurve=="65")
// 			int a=0;
//		cout<<"coilnum is"<<tempcoil.m_strCoilNum<<endl;
		curve=ts.CurveMatch(ts.coil[0],tempcoil,1,5);
		thick=ts.ThickMatch(&tempcoil,6);
		markflag=ts.Specmark(ts.coil[0],tempcoil);
		if(curve&&thick&&markflag)
		{
			COb *temp1=new COb(tempcoil);
			templist.AddItem(temp1);
		}
		else if(ts.MixMatch(tempcoil,0))
		{
			COb *temp1=new COb(tempcoil);
			templist.AddItem(temp1);
		}
	}
	FILE *fp1;
	if((fp1=fopen("Ctest.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	COb *temp1;
//	POSITION posr=list[BestC.index[0]].GetHeadPosition();
    for(int i=0;i<templist.GetTotal();i++)
	{
//		temp1=templist.GetNext(posr);
        temp1=templist.GetObject(i);
//		for(int j=0;j<4;j++)
//		{
		CString aaa=temp1->m_strCoilNum;
		fprintf(fp1,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",temp1->m_strCoilNum,temp1->m_nThick,temp1->m_nWeight,temp1->m_nWidth,temp1->m_strCurve,temp1->m_strTrademark,temp1->m_strOutmark,temp1->m_strOrderNum,temp1->m_nOuter,temp1->m_nStuffGroup,temp1->m_nSupplNum,temp1->m_strDate,temp1->m_strDegree,temp1->PRI);
//	    
//		}
//		fprintf(fp1,"\n\n");
	}
	fclose(fp1);
}

int CMyTS::Swap2(CList<COb,COb> &list2,TempCoil *Change)//变深度未排已排板卷两两交换
{
/*	int mm=0;
	VDS_best=BestC.Obj;
	while(mm<5)
	{
		VDS_Change[mm].Coilnum[0]="";
		VDS_Change[mm].Coilnum[1]="";
		VDS_Change[mm].Coilnum[2]="";
//		VDS_Change[mm].index[0]=0;
//		VDS_Change[mm].index[1]=0;
		VDS_Change[mm].minus=0;
		VDS_Change[mm].Obj=1000000;
		mm++;
	}
	for(int vd=0;vd<1;vd++)
	{
		int loop=VDS_list.GetCount();
	    POSITION pos=VDS_list.GetHeadPosition();
	    int counter=0;
	    CStack temp;
	    CStack *virstack;
	    float InitiObj=GetObj(VDS_list);
//		cout<<"InitiObj:"<<InitiObj<<endl;
	    int mm=0;
	    while(Change[mm].Coilnum[0]!="")
		{
				Mid_Change[mm].Coilnum[0]=Change[mm].Coilnum[0];
		        Change[mm].Coilnum[0]="";
				Ttemp[mm].Coilnum[0]="";
			    Mid_Change[mm].Coilnum[1]=Change[mm].Coilnum[1];
		        Change[mm].Coilnum[1]="";
				Ttemp[mm].Coilnum[1]="";
			    Mid_Change[mm].Coilnum[2]=Change[mm].Coilnum[2];
		        Change[mm].Coilnum[2]="";
				Ttemp[mm].Coilnum[2]="";
//		        Change[mm].index[0]=0;
//		        Change[mm].index[1]=0;
			    Mid_Change[mm].minus=Change[mm].minus;
		        Change[mm].minus=0;
			    Mid_Change[mm].Obj=Change[mm].Obj;
		        Change[mm].Obj=0;
				Ttemp[mm].Obj=0;
		        mm++;
				if(mm==6000)
					break;
			
		}
		for(int k=0;k<loop;k++)
		{
		    temp=VDS_list.GetNext(pos);
			if(temp.furnace.Fur_type=="EBB"||temp.furnace.Fur_type=="EBS")
				continue;
			CString swap_temp="";//用于记录此次交换中本炉(temp)交换结果存储的序号
		/***************将板卷放入虚拟交换炉子中****************/
/*			if(temp.isused==false&&temp.Swap_index!="")//5.28
			{
				
				CString str;
				int first=0;
				CString sindex=temp.Swap_index.Mid(first,4);
				int iindex=atoi(sindex);
				while(sindex!="")
				{
					int index;
	                if(vd-1>=0)
						index=vd-1;
					else
						index=0;
					if(Mid_Change[iindex].Coilnum[1]!=VDS_Change[index].Coilnum[1]&&Mid_Change[iindex].Coilnum[0]!="")//因为上次的已经换出去了
					{
						Change[counter].Coilnum[0]=Mid_Change[iindex].Coilnum[0];
						Ttemp[counter].Coilnum[0]=Mid_Change[iindex].Coilnum[0];
					    Change[counter].Coilnum[1]=Mid_Change[iindex].Coilnum[1];
						Ttemp[counter].Coilnum[1]=Mid_Change[iindex].Coilnum[1];
					    Change[counter].Obj=Round(InitiObj+Mid_Change[iindex].minus);
						Ttemp[counter].Obj=Change[counter].Obj;
					    Change[counter].minus=Mid_Change[iindex].minus;
                        str.Format("%d",counter);//5.28
					    if(counter>=0&&counter<10)
					        str="000"+str;
					    else if(counter>=10&&counter<100)
						    str="00"+str;
					    else if(counter>=100&&counter<1000)
						    str="0"+str;
					    swap_temp=swap_temp+str;//5.28
					    counter++;
					}
					first=first+4;
					sindex=temp.Swap_index.Mid(first,4);
					iindex=atoi(sindex);
					if(counter>=6000)
						break;
				}
				//检验上次交换换出的板卷是否可以在这次进行交换
				int index;
	            if(vd-1>=0)
					index=vd-1;
				else
					index=0;
				if(VDS_Change[index].Coilnum[0]!="")
				{
					virstack=new CStack;
				    COb tempob=VDS_Uncoil->GetObject(VDS_Uncoil->FindCoil(VDS_Change[index].Coilnum[0],NULL));
				    for(int l=0;l<4;l++)
					{
					    if(temp.coil[l].m_nOuter!=0)
						    virstack->coil[l]=temp.coil[l];
					}
					
				    for(int i=0;i<4;i++)
					{
					    bool falg=false;
				        if(temp.coil[i].m_nOuter!=0&&temp.SumWidth()-temp.coil[i].m_nWidth+tempob.m_nWidth<4700)
						{
						    COb pob=virstack->coil[i];

// 							float minusweight=0; //如果板卷优先级比较小，为了不让板卷被换出去，应在惩罚值上补一个差值
// 								float minusweight1=0; //与上面相反，为了鼓励紧急板卷被换近来
// 								if(pob.PRI<=2.4)
// 									minusweight=10;
// 								else if(pob.PRI<=7.2)
// 									minusweight=2.5;
//                                 else minusweight=0;
// 
// 								if(tempob.PRI<=2.4)
// 									minusweight1=-10;
// 								else if(tempob.PRI<=7.2)
// 									minusweight1=-2.5;
// 								else minusweight1=0;

						    virstack->coil[i]=tempob;
						    virstack->furnace=temp.furnace;
						    if (CheckMatch(*virstack)&&CheckYuliu(*virstack))
							{
							    CString str;
						        if(counter>=6000)
							        break;
							    Change[counter].Coilnum[0]=temp.coil[i].m_strCoilNum;
								Ttemp[counter].Coilnum[0]=temp.coil[i].m_strCoilNum;
							    Change[counter].Coilnum[1]=tempob.m_strCoilNum;
								Ttemp[counter].Coilnum[1]=tempob.m_strCoilNum;
							    Change[counter].Obj=InitiObj-GetC1(temp)-GetC2(temp)-GetOther(temp)+GetC1(*virstack)+GetC2(*virstack)+GetOther(*virstack);
								Ttemp[counter].Obj=Change[counter].Obj;
							    Change[counter].minus=Change[counter].Obj-InitiObj;
							    str.Format("%d",counter);//5.28
							    if(counter>=0&&counter<10)
								   str="000"+str;
							    else if(counter>=10&&counter<100)
								   str="00"+str;
							    else if(counter>=100&&counter<1000)
								   str="0"+str;
							    swap_temp=swap_temp+str;//5.28
							    counter++;
							    virstack->coil[i]=pob;
								if(counter>6000)
									break;
							}
						    else
					            virstack->coil[i]=pob;
						}
					}
				    delete virstack;
				}
				
			}
			else
			{
		        virstack=new CStack;
		        for(int l=0;l<4;l++)
				{
			        if(temp.coil[l].m_nOuter!=0)
				        virstack->coil[l]=temp.coil[l];
				}
// 				if(temp.coil[0].m_strCoilNum=="112432800"||temp.coil[1].m_strCoilNum=="112432800"||temp.coil[2].m_strCoilNum=="112432800")
// 						int a=0;
		/*******************************************************/
/*		        Getlist(VDS_Uncoil,temp);
		        for(int i=0;i<4;i++)
				{
				    bool falg=false;
			        if(temp.coil[i].m_nOuter!=0)
					{
				        for(int j=0;j<templist.GetTotal();j++)
						{
					        if(temp.SumWidth()-temp.coil[i].m_nWidth+templist.GetObject(j)->m_nWidth<4700)
							{
							    COb pob=virstack->coil[i];
// 								if(templist.GetObject(j)->m_strCurve=="65")
// 									int b=0;
// 								float minusweight=0; //如果板卷优先级比较小，为了不让板卷被换出去，应在惩罚值上补一个差值
// 								float minusweight1=0; //与上面相反，为了鼓励紧急板卷被换近来
// 								if(pob.PRI<=2.4)
// 									minusweight=10;
// 								else if(pob.PRI<=7.2)
// 									minusweight=2.5;
//                                 else minusweight=0;
// 
// 								if(templist.GetObject(j)->PRI<=2.4)
// 									minusweight1=-10;
// 								else if(templist.GetObject(j)->PRI<=7.2)
// 									minusweight1=-2.5;
// 								else minusweight1=0;
 							    virstack->coil[i]=templist.GetObject(j);
							    virstack->furnace=temp.furnace;
						        if(CheckMatch(*virstack))
								{
								    CString str;
								    if(counter>=6000)
									    break;
							        Change[counter].Coilnum[0]=temp.coil[i].m_strCoilNum;
									Ttemp[counter].Coilnum[0]=Change[counter].Coilnum[0];
							        Change[counter].Coilnum[1]=templist.GetObject(j)->m_strCoilNum;
                                    Ttemp[counter].Coilnum[1]=Change[counter].Coilnum[1];
//							        Change[counter].index[0]=temp.coil[i].index;
//							        Change[counter].index[1]=templist.FindCoil(templist.GetObject(j)->m_strCoilNum,templist.GetObject(j));
							        Change[counter].Obj=Round(InitiObj-GetC1(temp)-GetC2(temp)-GetOther(temp)+GetC1(*virstack)+GetC2(*virstack)+GetOther(*virstack));
									Ttemp[counter].Obj=Change[counter].Obj;
									Change[counter].minus=Change[counter].Obj-InitiObj;
								    str.Format("%d",counter);//5.28
									if(counter>=0&&counter<10)
										str="000"+str;
									else if(counter>=10&&counter<100)
										str="00"+str;
									else if(counter>=100&&counter<1000)
										str="0"+str;
								    swap_temp=swap_temp+str;//5.28
							        counter++;
								    virstack->coil[i]=pob;
								}
							    else
								    virstack->coil[i]=pob;
							}
						}
					}
				}
		        delete virstack;
			}
			temp.Swap_index=swap_temp;
            VDS_list.SetAt(VDS_list.FindIndex(k),temp);
			if (counter>=6000)
			{
				break;
			}
		}
		if (counter!=0)
		{
			int best;
		    best=GetBest(Change,counter);
		    int nbest=VDS_GetBest(counter,best);
		    if(Change[nbest].Obj<VDS_best)
			    VDS_best=Change[nbest].Obj;
		    VDS_Change[vd].Coilnum[0]=Change[nbest].Coilnum[0];
		    VDS_Change[vd].Coilnum[1]=Change[nbest].Coilnum[1];
		    VDS_Change[vd].Obj=Change[nbest].Obj;
		    VDS_Update(nbest);
		    VDS_Writemp(vd);
		}
		
	}
	int n=0;
	while (n<1)
	{
		if(VDS_Change[n].Coilnum[0]!="")
			n++;
		else
			break;
	}
	return n;*/
TempCoil Swap;
	float InitiObj=GetObj(mylist);
	Swap.Obj=0;
    int i=0;
	int loop=mylist.GetCount();
	for(i=0;i<loop;i++)
	{
		CStack temp=mylist.GetAt(mylist.FindIndex(i));
		CStack *virstack;
		virstack=new CStack;
		for(int l=0;l<4;l++)
		{
			if(temp.coil[l].m_nOuter!=0)
		    virstack->coil[l]=temp.coil[l];
		}
		Getlist(Uncoil,temp);
		for(int j=0;j<XN;j++)
		{
			if(temp.coil[j].m_strCoilNum!="")
			{
				COb pob_out=virstack->coil[j];
				for(int k=0;k<templist.GetTotal();k++)
				{
					COb pob_in=templist.GetObject(k);
					if(virstack->SumWidth()-temp.coil[j].m_nWidth+pob_in.m_nWidth<4700)
					{
						
    				    virstack->coil[j]=pob_in;
					    virstack->furnace=temp.furnace;
						if(CheckMatch(*virstack))
						{
							if(pob_out.m_strCoilNum=="114750800"&&pob_in.m_strCoilNum=="114512400")
								int a=0;
							float obj=Round(InitiObj+GetC1(temp)+GetC2(temp)-GetOther(temp)-GetC1(*virstack)-GetC2(*virstack)+GetOther(*virstack));
							if(obj>Swap.Obj)
							{
								bool flag=VDS_Check(pob_in.m_strCoilNum,pob_out.m_strCoilNum);
								if(flag==false||obj>BestC.Obj)
								{
									Swap.Coilnum[0]=pob_out.m_strCoilNum;
									Swap.Coilnum[1]=pob_in.m_strCoilNum;
									Swap.Obj=obj;
									virstack->coil[j]=pob_out;
								}
							}
						}
					}
					virstack->coil[j]=pob_out;
				}
			}
		}
		delete virstack;
	}
	VDS_Update(Swap);
	for(i=0;i<3;i++)
		{
		    TempbestC[ListIndex+1].Coilnum[i]=Swap.Coilnum[i];
			printf("%s	",Swap.Coilnum[i]);
		}
	printf("%f\n",Swap.Obj);
	    TempbestC[ListIndex+1].Obj=Swap.Obj;
		
	return 1;
}

double CMyTS::GetObj(CList<CStack,CStack> &list3) //获得目标函数
{
	double Obj=0;
	POSITION pos=list3.GetHeadPosition();
	CStack temp;
	int loop=list3.GetCount();
	int pobnum=0;
	for(int i=0;i<loop;i++)
	{
		temp=list3.GetNext(pos);

		Obj=Obj-GetC1(temp)-GetC2(temp)+GetOther(temp);
//		pobnum+=temp.Coil_Num;
	}
	Obj=Round(Obj);
	return Obj;
}

int CMyTS::GetBest(TempCoil *TempC,int num) //用于获得每次迭代中的最好解
{
	float maxobj=TempC[0].Obj;
	int maxIndex=0;
	for(int i=1;i<num;i++)
	{
		if(TempC[i].Obj>maxobj)
		{
			maxIndex=i;
			maxobj=TempC[i].Obj;
		}
	}
	return maxIndex;
}

void CMyTS::check(int best,int num,int type,FILE *fp) //找到不在禁忌表中的最好解 type=1:Normal;type=2:VDS
{
	bool flag;
	bool dir;
	int n=1;
	while(1)
	{
		if(type==2)
		    flag=0;
		else
			flag=CheckTabu(best,1);
		if(type==1)  
			dir=(Change[best].Obj>BestC.Obj);
		else 
			dir=(VDS_Change[best].Obj>BestC.Obj);
		if((flag==false)||(flag==true&&dir==true))
			break;
		else
		{
			if(type==1)
			    best=SearchNext(n,num,Change);
			else
				best=SearchNext(n,num,VDS_Change);
			n++;
		}
		if((type==2&&n==5)||(type==1&&n==num)||num==1)
			break;
	}
	if(type==1)
	{
	    for(int i=0;i<3;i++)
		{
		    TempbestC[ListIndex+1].Coilnum[i]=Change[best].Coilnum[i];
//		    TempbestC[ListIndex+1].index[i]=Change[best].index[i];
		}
	    TempbestC[ListIndex+1].Obj=Change[best].Obj;
	}
	else
	{
		for(int i=0;i<3;i++)
		{
		    TempbestC[ListIndex+1].Coilnum[i]=VDS_Change[best].Coilnum[i];
//		    TempbestC[ListIndex+1].index[i]=VDS_Change[best].index[i];
		}
	    TempbestC[ListIndex+1].Obj=VDS_Change[best].Obj;
	}
/*	bool flag=CheckTabu(best);
	bool dir=Change[best].Obj>BestC.Obj;
	if((flag==false)||(flag==true&&dir==true))
	{
		for(int i=0;i<3;i++)
		{
			TempbestC[cycle+1].Coilnum[i]=Change[best].Coilnum[i];
			TempbestC[cycle+1].index[i]=Change[best].index[i];
		}
		TempbestC[cycle+1].Obj=Change[best].Obj;
	}
	if(flag==true)
	{
		int sbest=GetSecond(best);
		flag=CheckTabu(sbest);
		if(flag==false)
		{
			for(int i=0;i<3;i++)
			{
				TempbestC[cycle+1].Coilnum[i]=Change[sbest].Coilnum[i];
				TempbestC[cycle+1].index[i]=Change[sbest].index[i];
			}
		}
	}*/
/*	if(TempbestC[cycle].Obj<BestC.Obj)
	{
		BestC.Obj=TempbestC[cycle+1].Obj;
		BestC.index[0]=cycle+1;
	}*/
//	cout<<"这次取最好的一次为："<<TempbestC[ListIndex+1].Coilnum[0]<<"  "<<TempbestC[ListIndex+1].Coilnum[1]<<"  "<<TempbestC[ListIndex+1].Coilnum[2]<<"  "<<TempbestC[ListIndex+1].Obj<<endl;
	if(TempbestC[ListIndex+1].Coilnum[0]=="109579820"&&TempbestC[ListIndex+1].Coilnum[1]=="109220100")
		int a=0;
	fprintf(fp,"这次去最好的一次为: %s	%s	%s	%f\n",TempbestC[ListIndex+1].Coilnum[0],TempbestC[ListIndex+1].Coilnum[1],TempbestC[ListIndex+1].Coilnum[2],TempbestC[ListIndex+1].Obj);
}

void CMyTS::UpdateTabu(int type) //更新禁忌表
{
	if(type==1)
	{
	    if(tabuindex==15)
		{
		    for(int i=0;i<14;i++)
			{
			    for(int j=0;j<3;j++)
				{
				    tabu[i][j]=tabu[i+1][j];
				}
			}
		    for(int i=0;i<3;i++)
			{
			    tabu[14][i]=TempbestC[ListIndex+1].Coilnum[i];
			}
		}
	    if(tabuindex<15)
		{
		    for(int i=0;i<3;i++)
			{
			    tabu[tabuindex][i]=TempbestC[ListIndex+1].Coilnum[i];
			}
		    tabuindex++;
		}
	}
	else
	{
//		int k=0;
//		while(VDS_Change[k].Coilnum[0]!=TempbestC[ListIndex+1].Coilnum[0])
//		{
		    if(tabuindex==15)
			{
			    for(int i=0;i<14;i++)
				{
				    for(int j=0;j<3;j++)
					{
					    tabu[i][j]=tabu[i+1][j];
					}
				}
			    for(int i=0;i<3;i++)
				{
				    tabu[14][i]=TempbestC[ListIndex+1].Coilnum[i];
				}
			}
		    if(tabuindex<15)
			{
			    for(int i=0;i<3;i++)
				{
				    tabu[tabuindex][i]=TempbestC[ListIndex+1].Coilnum[i];
				}
			    tabuindex++;
			}
//			k++;
//		}
		
	}
/*	if(TempbestC[ListIndex+1].Obj>BestC.Obj)
	{
		BestC.Obj=TempbestC[ListIndex+1].Obj;
		BestC.index[0]=ListIndex+1;
	}*/
/*	for(int i=0;i<=tabuindex;i++)
	{
		cout<<"tabu["<<i<<"]"<<"[0]"<<tabu[i][0]<<" "<<"tabu["<<i<<"]"<<"[1]"<<tabu[i][1]<<" "<<"tabu["<<i<<"]"<<"[2]"<<tabu[i][2]<<endl;
	}*/
}

bool CMyTS::CheckTabu(int index, int type)//检查禁忌表
{
	int count=0;
	if(type==1)
	{
	    for(int i=0;i<tabuindex;i++)
		{
			count=0;
		    for(int j=0;j<3;j++)
			{
			    for(int m=0;m<3;m++)
				{
				    if(tabu[i][j]==Change[index].Coilnum[m]) count++;
				}
			}
		    if(count>=3)
			    return true;
		}
	    return false;
	}
	else
	{
		for(int i=0;i<tabuindex;i++)
		{
			count=0;
		    for(int j=0;j<3;j++)
			{
			    for(int m=0;m<3;m++)
				{
				    if(tabu[i][j]==VDS_Change[index].Coilnum[m]) count++;
				}
			}
		    if(count>=3)
			    return true;
		}
	    return false;
	}
}


void CMyTS::Writetemp(CList<COb,COb> &list2,int type,FILE *fp)  //记录每一代的最好解
{
	CList<CStack,CStack> List;
	bool flag=false;
	if(ListIndex+1==10)
		int a=0;
	if(TempbestC[ListIndex+1].Obj>BestC.Obj)
	{
		BestC.Obj=TempbestC[ListIndex+1].Obj;
//		BestC.index[0]=ListIndex+1;
		Blist.RemoveAll();
		flag=true;
		is_update=true;
	}
	float my=GetObj(mylist);
	POSITION pos=mylist.GetHeadPosition();
	int loop=mylist.GetCount();
	CStack temp;
	if(type==1)
	{
	    for(int i=0;i<loop;i++)
		{
		    temp=mylist.GetNext(pos);
		    for(int j=0;j<4;j++)
			{
			    if(temp.coil[j].m_nOuter!=0)
				{
					if(temp.coil[j].m_strCoilNum==TempbestC[ListIndex+1].Coilnum[0])
					{
					    COb *pob=new COb(temp.coil[j]); //dream
					    temp.coil[j]=Uncoil->GetObject(Uncoil->FindCoil(TempbestC[ListIndex+1].Coilnum[1],NULL));
                        temp.coil[3]=Uncoil->GetObject(Uncoil->FindCoil(TempbestC[ListIndex+1].Coilnum[2],NULL));
						int del=Uncoil->FindCoil(TempbestC[ListIndex+1].Coilnum[1],NULL);
						delete Uncoil->GetObject(del);
				 	    Uncoil->Del(del);
						del=Uncoil->FindCoil(TempbestC[ListIndex+1].Coilnum[2],NULL);
						delete Uncoil->GetObject(del);
						Uncoil->Del(del);
					    Uncoil->AddItem(pob);
						temp.Coil_Num=4;
						mylist.SetAt(mylist.FindIndex(i),temp);
						break;
					}
				}
			}
		    if(flag==true)
			    Blist.AddTail(temp);
//		    List.AddTail(temp);
		}
/*		mylist.RemoveAll();
	    pos=List.GetHeadPosition();
	    loop=List.GetCount();
	    for(i=0;i<loop;i++)
		{
		    temp=List.GetNext(pos);
		    mylist.AddTail(temp);
		}*/
	}
	else if(type==2)
	{
//		int k=0; 
		for(int k=0;k<=0;k++)
		{
			pos=mylist.GetHeadPosition();
	        loop=mylist.GetCount();
			for(int i=0;i<loop;i++)
			{
				bool iflag=false;
				temp=mylist.GetNext(pos);
				for(int j=0;j<4;j++)
				{
				        if(temp.coil[j].m_strCoilNum==TempbestC[ListIndex+1].Coilnum[0]&&TempbestC[ListIndex+1].Coilnum[0]!="")
						{
					        COb *pob=new COb(temp.coil[j]);
//						    cout<<"第"<<j<<"个板卷为"<<temp.coil[j].m_strCoilNum<<endl;
//						    cout<<"eorror:VDS_Change[k].Coilnum[1]"<<VDS_Change[k].Coilnum[1]<<" "<<"VDS_Change[k].Coilnum[0]"<<VDS_Change[k].Coilnum[0]<<"  "<<k<<endl;
					        fprintf(fp,"%s	%s	%f	%d\n",TempbestC[ListIndex+1].Coilnum[0],TempbestC[ListIndex+1].Coilnum[1],TempbestC[ListIndex+1].Obj,k);
							temp.coil[j]=Uncoil->GetObject(Uncoil->FindCoil(TempbestC[ListIndex+1].Coilnum[1],NULL));
							int del=Uncoil->FindCoil(TempbestC[ListIndex+1].Coilnum[1],NULL);
							delete Uncoil->GetObject(del);
				 	        Uncoil->Del(del);
					        Uncoil->AddItem(pob);
/*							if(i==loop-1)
								mylist.RemoveTail();
							else
							    mylist.RemoveAt(mylist.FindIndex(i));
							mylist.AddTail(temp);*/
							mylist.SetAt(mylist.FindIndex(i),temp);
							iflag=true;
							break;
						}
				}
				if(iflag==true)
					break;
			}
			if((VDS_Change[k].Coilnum[0]==TempbestC[ListIndex+1].Coilnum[0])&&(VDS_Change[k].Coilnum[1]==TempbestC[ListIndex+1].Coilnum[1]))
				break;
		}
		if(flag==true)
		{
			pos=mylist.GetHeadPosition();
	        loop=mylist.GetCount();
			for(int i=0;i<loop;i++)
			{
				temp=mylist.GetNext(pos);
				Blist.AddTail(temp);
			}
			int a=GetObj(Blist);
		}
	}
	else
	{
		int loop=mylist.GetCount();
		bool iflag=false;
		for (int k=0;k<loop;k++)
		{
			temp=mylist.GetNext(pos);
			for(int i=0;i<4;i++)
			{
				if(temp.coil[i].m_nOuter!=0)
				{
					if (temp.coil[i].m_strCoilNum==TempbestC[ListIndex+1].Coilnum[0])
					{
						for (int n=0;n<loop;n++)
						{
							CStack temp1=mylist.GetAt(mylist.FindIndex(n));
							for (int j=0;j<4;j++)
							{
								if (temp1.coil[j].m_nOuter!=0&&temp1.coil[j].m_strCoilNum==TempbestC[ListIndex+1].Coilnum[1])
								{
									COb pob;
									pob=temp.coil[i];
									temp.coil[i]=temp1.coil[j];
									temp1.coil[j]=pob;
									mylist.SetAt(mylist.FindIndex(k),temp);
							        mylist.SetAt(mylist.FindIndex(n),temp1);
									iflag=true;
									break;
								}
							}
							if(iflag==true) break;
						}
					}
				}
				if(iflag==true) break;
			}
			if(iflag==true) break;
		}
		if(flag==true)
		{
			pos=mylist.GetHeadPosition();
	        loop=mylist.GetCount();
			for(int i=0;i<loop;i++)
			{
				temp=mylist.GetNext(pos);
				Blist.AddTail(temp);
			}
		}
	}
/*	mylist.RemoveAll();
	pos=List.GetHeadPosition();
	loop=List.GetCount();
	for(int i=0;i<loop;i++)
	{
		temp=List.GetNext(pos);
		mylist.AddTail(temp);
	}*/
	if(ListIndex+1>=30)
		int a=0;
	float a=GetObj(Blist);
	float b=GetObj(mylist);
	if(b!=TempbestC[ListIndex+1].Obj)
		int xy=0;
	if(ListIndex+1==30)
		int mm=1;
	fprintf(fp,"第%d代结果为%f\n",ListIndex+1,TempbestC[ListIndex+1].Obj);
//	float a=GetObj(mylist);
	
}

void CMyTS::Initial(CList<COb,COb> &list2,CList<CStack,CStack> &list3)//初始化
{
	total_PRI=0;
	int i;
	int loop=list2.GetCount();
	POSITION pos=list2.GetHeadPosition();
	COb pob;
	for(int i=0;i<loop;i++)
	{
		pob=list2.GetNext(pos);
		COb *temp=new COb(pob);
		COb *temp1=new COb(pob);
		total_PRI+=temp->PRI;
		Uncoil->AddItem(temp);
		VDS_Uncoil->AddItem(temp1);
	}
	loop=list3.GetCount();
	pos=list3.GetHeadPosition();
	CStack temp;
	for(i=0;i<loop;i++)
	{
		temp=list3.GetNext(pos);
		mylist.AddTail(temp);
		Blist.AddTail(temp);
		for(int j=0;j<XN;j++)
		{
			if(temp.coil[j].m_nOuter!=0)
			{
				int A=temp.coil[j].TimeDif(temp.coil[j].m_strDate,DATA);
				total_PRI+=temp.coil[j].PRI;
				if(A>=5&&A<=7)
				    Urgennum++;
			}
		}
	}
	BestC.Obj=GetObj(mylist);
}

int CMyTS::GetSecond(int best) //获得
{
	float maxobj;
    int maxIndex;
/*	if(best!=0)
	{
		maxobj=Change[0].Obj;
	    maxIndex=0;
	}
	else
	{
		maxobj=Change[1].Obj;
	    maxIndex=1;
	}
	for(int i=1;i<6000;i++)
	{
		if((Change[i].Obj>maxobj)&&i!=best)
		{
			maxIndex=i;
			maxobj=Change[i].Obj;
		}
	}*/
	return maxIndex;
}

void CMyTS::Write(COb *pob,CList<COb,COb> &list1,CList<COb,COb> &list2,CList<CStack,CStack> &list3,int *parameter,FILE *ffp) //输出结果
{
	int num=0;    //紧急板卷个数
	float PRI=0;
	float obj=0;
	int i;
	FILE *fp;
	int NHBnum=0;
	int NHSnum=0;
	int HHBnum=0;
	int HHSnum=0;
	int EBBnum=0;
	int EBSnum=0;
	if((fp=fopen("TS.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	int tn=list1.GetCount()+list2.GetCount();
    list3.RemoveAll();
	list1.RemoveAll();
	list2.RemoveAll();
   	 float ww = 0;
	 float wh=0;
	 float C1=0;
	 float C2=0;
	 SetOrder(Blist,2);
	 CStack ts;
	 POSITION pos=Blist.GetHeadPosition();
	 for(int i=0;i<Blist.GetCount();i++)
	 {  
		//垛与炉子搭配
 		ts=Blist.GetNext(pos);
		ts.SetOrder();
		C1=C1+GetC1(ts);
		C2=C2+GetC2(ts);
		bool is_HH=false;
		for(int k=0;k<XN;k++)
		{
			if(ts.coil[k].m_nOuter!=0)
			{
				if(atoi(ts.coil[k].m_strCurve)>60)
				{
					is_HH=true;
					break;
				}
			}
		}
		if(is_HH&&ts.furnace.Fur_type.Mid(0,2)!="HH")
			ts.furnace.Fur_type="HH"+ts.furnace.Fur_type.Mid(2,1);
		if(ts.furnace.Fur_type=="NHB"||ts.furnace.Fur_type=="NHS")
		{
			if(ts.SumWeight()<=99&&!ts.outersign&&NHSnum<parameter[2])
			{
				for(int j=0;j<XN;j++)
				{
					if (ts.coil[j].m_nOuter!=0)
					{
						PRI+=ts.coil[j].PRI;
						int A=ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA);
						if(A>=5&&A<=7)
							num++;
						ts.coil[j].m_nStoveNum=3001+NHSnum;
						ts.m_nStoveNum=3001+NHSnum;
						list1.AddTail(ts.coil[j]);
						fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
					}
				}
			    fprintf(fp,"%f	%d\n",ts.SumWeight(),ts.SumWidth());
			    fprintf(fp,"\n");
			    Blist.SetAt(Blist.FindIndex(i),ts);
			    list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			    NHSnum++;
			}
			else 
			{
				for(int j=0;j<XN;j++)
				{
					if (ts.coil[j].m_nOuter!=0)
					{
						int A=ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA);
						PRI+=ts.coil[j].PRI;
						if(A>=5&&A<=7)
							num++;
						ts.coil[j].m_nStoveNum=1001+NHBnum;
						ts.m_nStoveNum=1001+NHBnum;
						list1.AddTail(ts.coil[j]);
						fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
					}
				}
			    fprintf(fp,"%f	%d\n",ts.SumWeight(),ts.SumWidth());
			    fprintf(fp,"\n");
			    Blist.SetAt(Blist.FindIndex(i),ts);
			    list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			    NHBnum++;
			}
		}
		else if(ts.furnace.Fur_type=="HHB"||ts.furnace.Fur_type=="HHS")
		{
			if(ts.SumWeight()<=99&&!ts.outersign&&HHSnum<parameter[4])
			{
				for(int j=0;j<XN;j++)
				{
					if (ts.coil[j].m_nOuter!=0)
					{
						int A=ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA);
						PRI+=ts.coil[j].PRI;
						if(A>=5&&A<=7)
							num++;
						ts.coil[j].m_nStoveNum=4001+HHSnum;
						ts.m_nStoveNum=4001+HHSnum;
						list1.AddTail(ts.coil[j]);
						fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
					}
				}
			    fprintf(fp,"%f	%d\n",ts.SumWeight(),ts.SumWidth());
			    fprintf(fp,"\n");
			    Blist.SetAt(Blist.FindIndex(i),ts);
			    list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			    HHSnum++;
			}
			else
			{
				for(int j=0;j<XN;j++)
				{
					if (ts.coil[j].m_nOuter!=0)
					{
						int A=ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA);
						PRI+=ts.coil[j].PRI;
						if(A>=5&&A<=7)
							num++;
						ts.coil[j].m_nStoveNum=2001+HHBnum;
						ts.m_nStoveNum=2001+HHBnum;
						list1.AddTail(ts.coil[j]);
						fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
					}
				}
			    fprintf(fp,"%f	%d\n",ts.SumWeight(),ts.SumWidth());
			    fprintf(fp,"\n");
			    Blist.SetAt(Blist.FindIndex(i),ts);
			    list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			    HHBnum++;
			}
		}
		else if(ts.furnace.Fur_type=="EBB"||ts.furnace.Fur_type=="EBS")
		{
			if(ts.SumWeight()<=99&&!ts.outersign&&EBSnum<parameter[7])
			{
				for(int j=0;j<XN;j++)
				{
					if (ts.coil[j].m_nOuter!=0)
					{
						int A=ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA);
						PRI+=ts.coil[j].PRI;
						if(A>=5&&A<=7)
							num++;
						ts.coil[j].m_nStoveNum=6001+EBSnum;
						ts.m_nStoveNum=6001+EBSnum;
						list1.AddTail(ts.coil[j]);
						fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
					}
				}
			    fprintf(fp,"%f	%d\n",ts.SumWeight(),ts.SumWidth());
			    fprintf(fp,"\n");
			    Blist.SetAt(Blist.FindIndex(i),ts);
			    list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			    EBSnum++;
			}
			else
			{
				for(int j=0;j<XN;j++)
				{
					if (ts.coil[j].m_nOuter!=0)
					{
						int A=ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA);
						PRI+=ts.coil[j].PRI;
						if(A>=5&&A<=7)
							num++;
						ts.coil[j].m_nStoveNum=5001+EBBnum;
						ts.m_nStoveNum=5001+EBBnum;
						list1.AddTail(ts.coil[j]);
						fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
					}
				}
			    fprintf(fp,"%f	%d\n",ts.SumWeight(),ts.SumWidth());
			    fprintf(fp,"\n");
			    Blist.SetAt(Blist.FindIndex(i),ts);
			    list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			    EBBnum++;
			}
		}
/*		if(ts.furnace.Fur_type=="NHB")
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 1001+NHBnum;
					ts.m_nStoveNum=1001+NHBnum;
					if(ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA)<=13)
						num++;
				    fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
				}
			}
			fprintf(fp,"f%	d%\n",ts.SumWeight(),ts.SumWidth());
			fprintf(fp,"\n");
			Blist.SetAt(Blist.FindIndex(i),ts);
			list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			NHBnum++;
		}
		else if(ts.furnace.Fur_type=="HHB")
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 2001+HHBnum;
					ts.m_nStoveNum=2001+HHBnum;
					if(ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA)<=13)
						num++;
				    fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
				}
			}
			fprintf(fp,"f%	d%\n",ts.SumWeight(),ts.SumWidth());
			fprintf(fp,"\n");
			Blist.SetAt(Blist.FindIndex(i),ts);
			list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			HHBnum++;
		}
		else if(ts.furnace.Fur_type=="NHS")
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 3001+NHSnum;
					ts.m_nStoveNum=3001+NHSnum;
					if(ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA)<=13)
						num++;
				    fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
				}
			}
			fprintf(fp,"f%	d%\n",ts.SumWeight(),ts.SumWidth());
			fprintf(fp,"\n");
			Blist.SetAt(Blist.FindIndex(i),ts);
			list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			NHSnum++;
		}
		else if(ts.furnace.Fur_type=="HHS")
		{
			for(int j=0;j<XN;j++)
			{         //给钢卷加上炉子号
				if(ts.coil[j].m_nOuter!=0)
				{
					ts.coil[j].m_nStoveNum = 4001+HHSnum;
					ts.m_nStoveNum=4001+HHSnum;
					if(ts.coil[j].TimeDif(ts.coil[j].m_strDate,DATA)<=13)
						num++;
				    fprintf(fp,"%d	%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",ts.coil[j].m_nStoveNum,ts.coil[j].m_strCoilNum,ts.coil[j].m_nThick,ts.coil[j].m_nWeight,ts.coil[j].m_nWidth,ts.coil[j].m_strCurve,ts.coil[j].m_strTrademark,ts.coil[j].m_strOutmark,ts.coil[j].m_strOrderNum,ts.coil[j].m_nOuter,ts.coil[j].m_nStuffGroup,ts.coil[j].m_nSupplNum,ts.coil[j].m_strDate,ts.coil[j].m_strDegree,GetPRI(ts.coil[j]));
				}
			}
			fprintf(fp,"f%	d%\n",ts.SumWeight(),ts.SumWidth());
			fprintf(fp,"\n");
			Blist.SetAt(Blist.FindIndex(i),ts);
			list3.AddTail(Blist.GetAt(Blist.FindIndex(i)));
			HHSnum++;
		}*/
	 }

	 pos=Blist.GetHeadPosition();
	 CStack TS;
	 ww=0;
	 wh=0;
	 for(i=0;i<Blist.GetCount();i++)
	{
		 TS=Blist.GetNext(pos);
		    TS.SumWeight();   //求垛重
		    TS.SumWidth();
	        ww+=TS.SWeight;   //求总重
			wh+=TS.SWidth;   //求总重
	}
	 float totalweight=ww/(NHBnum+NHSnum+HHBnum+HHSnum);
	 int totalwidth=wh/(NHBnum+NHSnum+HHBnum+HHSnum);

	 BestC.Obj=GetObj(list3);
	 
	 printf("最有值:%f\n",BestC.Obj);
	 //fprintf(ffp,"改进结果: 平均重量: %f	平均高度: %d	紧急板卷数量: %d	C1: %f	C2: %f	PRI: %f	total: %f\n",totalweight,totalwidth,num,C1,C2,PRI,BestC.Obj);
  //   fprintf(ffp,"NHS:%d	NHB:%d	HHS:%d	HHB:%d	TOTA:%d",NHSnum,NHBnum,HHSnum,HHBnum,Blist.GetCount());
	 //	int mm=list3.GetCount();
	 /*----------添加剩余板卷---------------*/
	 CStack tt;
	 for(int k=0;k<tn;k++)
	 {
		BOOL aa;
		aa=FALSE;
        for(int i=0;i<list3.GetCount();i++)
		{
			for(int j=0;j<XN;j++)
			{         
			    if(list3.GetAt(list3.FindIndex(i)).coil[j].m_nOuter!=0)
				{      //产生使用钢卷链表
				
					CString aaa1=list3.GetAt(list3.FindIndex(i)).coil[j].m_strCoilNum;
					if(pob[k].m_strCoilNum==list3.GetAt(list3.FindIndex(i)).coil[j].m_strCoilNum)
					{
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
             list2.AddTail(pob[k]);
		}
		else list1.AddTail(pob[k]);
	 }
	 
	/********************输出剩余板卷******************************/
	FILE *fp1;
	COb temp;
	if((fp1=fopen("Crest.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
    for(i=0;i<Uncoil->GetTotal();i++)
	{
        temp=Uncoil->GetObject(i);
//		COb *temp1=new COb(temp);
		if(temp.m_nOuter!=0)
		    fprintf(fp1,"%s	%f	%f	%d	%s	%s	%s	%s	%d	%s	%s	%s	%s	%f\n",temp.m_strCoilNum,temp.m_nThick,temp.m_nWeight,temp.m_nWidth,temp.m_strCurve,temp.m_strTrademark,temp.m_strOutmark,temp.m_strOrderNum,temp.m_nOuter,temp.m_nStuffGroup,temp.m_nSupplNum,temp.m_strDate,temp.m_strDegree,GetPRI(temp));
	}
	fclose(fp1);
	

}

bool CMyTS::CheckMatch(CStack ts) //检查是否匹配
{
   int center=0;
   int i;
	float maxweight=ts.coil[0].m_nWeight;
	for(int i=0;i<XN;i++)
	{
		if(ts.coil[i].m_nOuter!=0)
		{
			if(ts.coil[i].m_nWeight>maxweight)
			{
				center=i;
				maxweight=ts.coil[i].m_nWeight;
			}
		}
	}
	bool flag=true;
    for(i=0;i<4;i++)
	{
		if(ts.coil[i].m_nOuter!=0)//ts.coil[i].m_nOuter!=0)
		{
			if(ts.coil[center].MixMatch(ts.coil[i]))
				flag=flag&&true;
			else
			{
				if(ts.coil[center].CurveMatch(ts.coil[i])&&ts.coil[center].ThickMatch(ts.coil[i]))
					flag=flag&&true;
				else
					return false;
			}
		}
	}
 	return flag;
}

bool CMyTS::Mixmatch(CStack ts) //特殊搭配
{
	int num=0;
	int num1=0;
	int num2=0;
	int num3=0;
	bool flag=false;
	for(int i=0;i<ts.Coil_Num;i++)
	{
		int curve=atoi(ts.coil[i].m_strCurve);
		int order=atoi(ts.coil[i].m_strOrderNum.Mid(1,1));
		int mark=atoi(ts.coil[i].m_strOutmark.Mid(2,1));
		if(ts.coil[i].IsMix()==true)
			return false;
		if(((ts.coil[i].m_strCurve=="64"||atoi(ts.coil[i].m_strCurve)==4)&&atoi(ts.coil[i].m_strOutmark.Mid(2,1))<1&&ts.coil[i].m_nThick>0.9)||((atoi(ts.coil[i].m_strCurve)==5)||ts.coil[i].m_strCurve=="65")&&ts.coil[i].m_nThick<1.1&&ts.CheckOutMark(ts.coil[i].m_strOutmark,ts.coil[i])==37)
		{
			num++;
		}
		if(((atoi(ts.coil[i].m_strCurve)==5||ts.coil[i].m_strCurve=="65")&&ts.coil[i].m_strOutmark!="DT3480D1"&&ts.coil[i].m_nThick>1.5)||((atoi(ts.coil[i].m_strCurve)==5||ts.coil[i].m_strCurve=="65")&&ts.coil[i].m_strOutmark=="DT3480D1"&&ts.coil[i].m_nThick<1.1))
		{
			num1++;
		}
		if(((curve==1||curve==2)&&order>=0&&order<=9&&ts.coil[i].m_nThick>0.65&&ts.coil[i].m_nThick<1.06&&((ts.coil[i].m_nThick>0.696&&ts.coil[i].m_nThick<0.707)||(ts.coil[i].m_nThick>0.796&&ts.coil[i].m_nThick<0.808)||(ts.coil[i].m_nThick>0.896&&ts.coil[i].m_nThick<0.909)||(ts.coil[i].m_nThick>0.996&&ts.coil[i].m_nThick<1.01)))||((curve==11||curve==12||curve==13)&&mark<2&&ts.coil[i].m_nThick<1.1))
		{
			num2++;
		}
		if((curve==64||curve==4)&&(ts.coil[i].m_strOutmark=="DQ0240D1"||(ts.coil[i].m_nThick>2.0&&ts.coil[i].m_strOutmark=="AP0740D5")))
		{
			num3++;
		}
	}
	if(((num==ts.Coil_Num)||(num1==ts.Coil_Num)||(num2==ts.Coil_Num)||(num3==ts.Coil_Num))&&flag!=true)
		return true;
	else
		return false;
}

int CMyTS::SearchNext(int num,int total,TempCoil *TChange) //当最好解在紧急表中时,寻找下一个最好解
{
	int minindex;
	int index=0;
	for (int i=0;i<=num;i++)
	{
		double mini=10000000;
		for(int j=0;j<total;j++)
		{
			if(Ttemp[j].Obj<mini)
			{
				minindex=j;
				mini=Ttemp[j].Obj;
			}
		}
		if(mini==10000000)
		{
			index=0;
			break;
		}
		if(i<num)
			Ttemp[minindex].Obj=10000000;
		else
		{
			Ttemp[minindex].Obj=10000000;
			index=minindex;
		}
	}
	return index;
}

void CMyTS::Swap3(int bn) //已排板卷内部交换
{
	float tempweight=0;
	SetOrder(mylist,1);
	CStack temp1,temp2;
	CStack *virstack,*virstack1;
	int loop=mylist.GetCount();
	COb pob,pob1;
	int i,j,m,n;
	int mm=0;
	float InitiObj=GetObj(mylist);
// 	while(Change[mm].Coilnum[0]!="")
// 	{
// 		Change[mm].Coilnum[0]="";
// 		Change[mm].Coilnum[1]="";
// 		Change[mm].Coilnum[2]="";
// 		Change[mm].minus=0;
// 		Change[mm].Obj=0;
// 		mm++;
// 	}
	
	/**************************************************/
	for(i=bn;i<loop;i++)
	{
		temp1=mylist.GetAt(mylist.FindIndex(i));
		if(temp1.furnace.Fur_type=="EBB"||temp1.furnace.Fur_type=="EBS")
			continue;
		tempweight=temp1.SumWidth();
		virstack=new CStack;
		for(int l=0;l<4;l++)
		{
			if(temp1.coil[l].m_nOuter!=0)
				virstack->coil[l]=temp1.coil[l];
		}
		for(j=0;j<4;j++)
		{
			if(temp1.coil[j].m_nOuter!=0)
			{
				pob=temp1.coil[j];
				for(m=0;m<loop;m++)
				{
					if(m!=i)
					{
						temp2=mylist.GetAt(mylist.FindIndex(m));
						if(temp2.furnace.Fur_type=="EBB"||temp2.furnace.Fur_type=="EBS")
			                continue;
						virstack1=new CStack;
						for(int l=0;l<4;l++)
						{
			                if(temp2.coil[l].m_nOuter!=0)
				                virstack1->coil[l]=temp2.coil[l];
						}
						for(n=0;n<4;n++)
						{
							if(temp2.coil[n].m_nOuter!=0)
							{
								pob1=virstack1->coil[n];
								virstack->coil[j]=virstack1->coil[n];
								virstack1->coil[n]=pob;
								virstack->furnace=temp1.furnace;
								virstack->Coil_Num=temp1.Coil_Num;
								virstack1->furnace=temp2.furnace;
								virstack1->Coil_Num=temp2.Coil_Num;
								if(!CheckMatch(*virstack)||!(virstack->SumWidth()<tempweight)||!CheckMatch(*virstack1)||virstack->SumWidth()>4700||virstack1->SumWidth()>4700)
								{
								    virstack->coil[j]=pob;
								    virstack1->coil[n]=pob1;
								}
								else
								{
								    pob=temp2.coil[n];
								    tempweight=virstack->SumWidth();
								}
								
							}
						}
						if(virstack->SumWidth()<temp1.SumWidth())
						{
//						    mylist.RemoveAt(mylist.FindIndex(m));
//						    mylist.InsertBefore(mylist.FindIndex(m),*virstack1);
							mylist.SetAt(mylist.FindIndex(m),*virstack1);
							mylist.SetAt(mylist.FindIndex(i),*virstack);
							delete virstack1;
							break;
						}
						else 
							delete virstack1;
					}
					
				}
			}
		}
		if(virstack->SumWidth()<temp1.SumWidth())
		{
//			mylist.SetAt(mylist.FindIndex(m),*virstack1);
//			mylist.SetAt(mylist.FindIndex(i),*virstack);
//			mylist.RemoveAt(mylist.FindIndex(i));
//			mylist.AddTail(*virstack);
			delete virstack;
			break;
		}
		else
		{
			delete virstack;
		}
	}
}

double CMyTS::GetC1(CStack ts) //确定参数C1
{
//	CMainFrame* pMf = (CMainFrame*)AfxGetMainWnd();
//	CC4Doc *pDoc=(CC4Doc*)pMf->GetActiveDocument();
	double obj=0;
	bool HH=false;
	int HHnum=0;
	//定优先级
	for(int i=0;i<4;i++)
	{ 
	    if(ts.coil[i].m_nOuter!=0)
		{
			if(atoi(ts.coil[i].m_strCurve)>=60)
			{
				HH=true;
				HHnum=atoi(ts.coil[i].m_strCurve);
				break;
			}
		}
	}
	int a[5];
	int b[5];
	int c[2][5];
	for(int i=0;i<4;i++)
	{ 
	    if(ts.coil[i].m_nOuter!=0)
		{
			if(atoi(ts.coil[i].m_strCurve)<60&&HH==true)
			{
				obj=0.1*(68-atoi(ts.coil[i].m_strCurve));
			}
		}
	}
	obj=Round(obj);
	return obj;
}

double CMyTS::GetC2(CStack ts)//确定参数C2
{
	double obj=0;
	double mini=8000000;
// 	float maxweight=ts.coil[0].m_nWeight;
// 	for(int i=0;i<XN;i++)
// 	{
// 		if(ts.coil[i].m_nOuter!=0)
// 		{
// 			if(ts.coil[i].m_nWeight>maxweight)
// 			{
// 				center=i;
// 				maxweight=ts.coil[i].m_nWeight;
// 			}
// 		}
// 	}
	for(int center=0;center<=XN;center++)
	{
		obj=0;
		if(ts.coil[center].m_nOuter==0)
			continue;
		for(int i=0;i<XN;i++)
		{
			if(ts.coil[i].m_nOuter!=0)
			{
				if(ts.coil[center].MixMatch(ts.coil[i]))
				{
					if(ts.coil[center].CurveMatch(ts.coil[i]))//退货曲线
					{
						obj+=0;
					}
					else
						obj+=0.5*abs(atoi(ts.coil[center].m_strCurve)-atoi(ts.coil[i].m_strCurve));
					obj+=2*abs(ts.coil[center].m_nThick-ts.coil[i].m_nThick);
					obj+=0.017*abs(ts.coil[center].m_nOuter-ts.coil[i].m_nOuter);
				}
				else
				{
					if(ts.coil[center].CurveMatch(ts.coil[i]))//退货曲线
					{
						obj+=0;
					}
					else
						obj+=1000000;
					if(ts.coil[center].ThickMatch(ts.coil[i]))//厚度
						obj+=2*abs(ts.coil[center].m_nThick-ts.coil[i].m_nThick);
					else
						obj+=1000000;
					obj+=0.017*abs(ts.coil[center].m_nOuter-ts.coil[i].m_nOuter);
				}
			}
		}
		if(mini>obj)
			mini=obj;
	}
	
	return Round(mini);
}

double CMyTS::GetOther(CStack ts) //剩余容量费用
{
	double obj=0;
// 	obj+=0.5*(155-ts.SumWeight());
// 	obj+=0.03*(4700-ts.SumWidth());
	for(int i=0;i<XN;i++)
	{
		if(ts.coil[i].m_nOuter!=0)
		{
			obj+=ts.coil[i].PRI;
		}
	}
	obj+=ts.SumWeight();
	obj=Round(obj);
	return obj;
}

void CMyTS::VDS_Writemp(int num)
{
	CList<CStack,CStack> List;
	POSITION pos=VDS_list.GetHeadPosition();
	int loop=VDS_list.GetCount();
	CStack temp;
//	float obj=GetObj(VDS_list);
	for(int k=0;k<loop;k++)
	{
		temp=VDS_list.GetNext(pos);
		temp.isused=false;
		for(int i=0;i<4;i++)
		{
			if(temp.coil[i].m_strCoilNum==VDS_Change[num].Coilnum[0])
			{
				for(int j=0;j<VDS_Uncoil->GetTotal();j++)
				{
					if(VDS_Uncoil->GetObject(j)->m_strCoilNum==VDS_Change[num].Coilnum[1])
					{
						COb *pob=new COb(temp.coil[i]);
						temp.coil[i]=VDS_Uncoil->GetObject(j);
						int del=VDS_Uncoil->FindCoil(VDS_Change[num].Coilnum[1],NULL);
						delete VDS_Uncoil->GetObject(del);
						VDS_Uncoil->Del(del);
						VDS_Uncoil->AddItem(pob);
						temp.isused=true;
						break;
					}
				}
			}
		}
		List.AddTail(temp);
	}
	VDS_list.RemoveAll();
	pos=List.GetHeadPosition();
	loop=List.GetCount();
//	obj=GetObj(List);
	for(int i=0;i<loop;i++)
	{
		temp=List.GetNext(pos);
		VDS_list.AddTail(temp);
	}
//	obj=GetObj(VDS_list);
	/*********************测试**********************/
/*	pos=VDS_list.GetHeadPosition();
	loop=VDS_list.GetCount();
	for(k=0;k<loop;k++)
	{
		temp=VDS_list.GetNext(pos);
		for(int i=0;i<4;i++)
		{
			if(temp.coil[i].m_strCoilNum==VDS_Change[num].Coilnum[1])
			{ 
				cout<<temp.coil[i].m_strCoilNum<<"  "<<VDS_Change[num].Coilnum[1]<<" "<<i<<endl;
				int a=0;
			}
		}
	}*/
}

void CMyTS::VDS_Init()
{
	VDS_list.RemoveAll();
	POSITION pos=mylist.GetHeadPosition();
	int loop=mylist.GetCount();
	CStack temp;
	for(int i=0;i<loop;i++)
	{
		temp=mylist.GetNext(pos);
		VDS_list.AddTail(temp);
	}
	while(VDS_Uncoil->GetTotal()!=0)
	{
		delete VDS_Uncoil->GetObject(VDS_Uncoil->GetTotal()-1);
		VDS_Uncoil->Del(VDS_Uncoil->GetTotal()-1);
	}
	COb pob;
	for(int i=0;i<Uncoil->GetTotal();i++)
	{
		pob=Uncoil->GetObject(i);
//		COb *temp=new COb(pob);
		VDS_Uncoil->AddItem(pob);
	}
}

bool CMyTS::VDS_Check(CString CN1, CString CN2)
{
/*	cout<<endl;
	for(int b=0;b<2;b++)
	{
		cout<<"tabu["<<b<<"]:"<<VDS_tabu[b][0]<<" "<<"tabu["<<b<<"]:"<<VDS_tabu[b][1]<<endl;
	}
	cout<<"CN1:"<<CN1<<" "<<"CN2:"<<CN2<<endl;*/

	
	for(int i=0;i<15;i++)
	{
		if((VDS_tabu[i][0]==CN1&&VDS_tabu[i][1]==CN2)||(VDS_tabu[i][0]==CN2&&VDS_tabu[i][1]==CN1))
		{
//			cout<<"exchange:"<<CN1<<" "<<CN2<<endl; 
			return true;
		}
		else if((VDS_tabu[i][1]==CN1)||(VDS_tabu[i][0]==CN2)||(VDS_tabu[i][1]==CN2)||(VDS_tabu[i][0]==CN1))
			return true;
	}
/*	if((VDS_tabu[1][1]==CN1)||(VDS_tabu[1][0]==CN2)||(VDS_tabu[0][1]==CN1)||(VDS_tabu[0][0]==CN2))
		return true;*/
	return false;
}

void CMyTS::VDS_Update(TempCoil Swap)
{
/*	if(num<2)
	{
		VDS_tabu[num][0]=Change[num].Coilnum[0];
		VDS_tabu[num][1]=Change[num].Coilnum[1];
	}
	else
	{
		VDS_tabu[0][0]=VDS_tabu[1][0];
		VDS_tabu[0][1]=VDS_tabu[1][1];
		VDS_tabu[1][0]=Change[num].Coilnum[0];
		VDS_tabu[1][1]=Change[num].Coilnum[1];
	}*/
	for(int i=0;i<14;i++)
	{
		VDS_tabu[i][0]=VDS_tabu[i+1][0];
		VDS_tabu[i][1]=VDS_tabu[i+1][1];
	}
	VDS_tabu[14][0]=Swap.Coilnum[0];
	VDS_tabu[14][1]=Swap.Coilnum[1];
	
}

int CMyTS::VDS_GetBest(int num,int best)
{
	bool flag;
	bool dir;
	int nbest=best;
	int n=1;
	Ttemp[best].Obj=10000000;
	while(1)
	{
		flag=VDS_Check(Change[nbest].Coilnum[0],Change[nbest].Coilnum[1]);
//		flag=false;
		dir=(Change[nbest].Obj<VDS_best);
		if((flag==false)||dir==true)
			return nbest;
		else
		{
			nbest=SearchNext(0,num,Change);
			n++;
		}
		if(n==num)
		{
			if(selectnum>=num)
				selectnum=0;
			nbest=selectnum;
			selectnum++;
			break;
		}
	}
	return nbest;
}

void CMyTS::SetOrder(CList<CStack,CStack> &Olist,int type)//type=1:按照高度排序(由小到大);type=2:按照重量排序
{
	int loop=Olist.GetCount();
	CStack temp;
	CStack min_ts;
	int min_index;
	for(int i=0;i<loop;i++)
	{
		min_ts=Olist.GetAt(Olist.FindIndex(i));
		min_index=i;
		for(int j=i+1;j<loop;j++)
		{
			temp=Olist.GetAt(Olist.FindIndex(j));
			if((min_ts.SumWidth()>=temp.SumWidth()&&type==1)||(min_ts.SumWeight()>=temp.SumWeight()&&type==2))
			{
				min_index=j;
				min_ts=temp;
			}
		}
		if(i!=min_index)
		{
			Olist.RemoveAt(Olist.FindIndex(min_index));
			Olist.InsertBefore(Olist.FindIndex(i),min_ts);
		}
		
	}
/*	POSITION pos1=mylist.GetHeadPosition();
	CStack temp1;
	for(i=0;i<loop;i++)
	{
		temp1=mylist.GetNext(pos1);
		cout<<"排序:"<<temp1.SumWidth()<<endl;
	}*/
}

float CMyTS::GetPRI(COb pob)
{
	float obj=0;
	int num=0;
	int a[5];
	int b[5];
	int c[2][5];
	int j;
	Para C4;
	/**这个地方加在库时间**/
			int minus;
			if (pob.m_strProductDate=="00000000")
			{
		        minus=0;
			}
	        else
			{
		        minus=pob.TimeDif(DATA,DATA);
			}
	        if((0-minus)>C4.mypara.m_warehouse_a1)
			{ 
		        num++;
		        a[4]=num;
		        b[4]=C4.mypara.m_warehouse_a;
			}
//	        else {num++;a[4]=num;b[4]=para.m_warehouse_b;}
			else{a[4]=1;b[4]=60;}
			/**这个地方加合同完整性**/
	        if (pob.m_nPermitPass>=C4.mypara.m_hetong_a1)
			{
		       if (pob.m_nWeight+C4.mypara.m_hetong_a2>=pob.m_nProcessLess)
			   {
			       num++;
			       a[3]=num;
			       b[3]=C4.mypara.m_hetong_b;
			   }
		       else
			   {
			       num++;
			       a[3]=num;
			       b[3]=C4.mypara.m_hetong_a;
			   }
			}
	        else {a[3]=1;b[3]=60;}


			/**板卷厚度、特殊出钢记号、特殊退火曲线**/
			if (pob.m_nThick<0.65||pob.m_strCurve=="11"||pob.m_strCurve=="12"||pob.m_strCurve=="13"||pob.m_strCurve=="34"||pob.m_strCurve=="35"||pob.m_strCurve=="36"||pob.m_strCurve=="66"||pob.m_strCurve=="67"||pob.m_strCurve=="68"
				||pob.m_strOutmark=="DQ0240D1"||pob.m_strOutmark=="IP1240D1"||pob.m_strOutmark=="DU3340D1"||pob.m_strOutmark=="DT3480D1")
			{
				num++;
				a[2]=num;
				if (pob.m_strOutmark=="DQ0240D1"||pob.m_strOutmark=="IP1240D1"||pob.m_strOutmark=="DU3340D1"||pob.m_strOutmark=="DT3480D1")
					b[2]=C4.mypara.m_special_a;
				if(pob.m_strCurve=="11"||pob.m_strCurve=="12"||pob.m_strCurve=="13"||pob.m_strCurve=="34"||pob.m_strCurve=="35"||pob.m_strCurve=="36"||pob.m_strCurve=="66"||pob.m_strCurve=="67"||pob.m_strCurve=="68")
					b[2]=C4.mypara.m_special_b;
				if(pob.m_nThick<0.65)
					b[2]=C4.mypara.m_special_c;
			}
			else {a[2]=1;b[2]=60;}

			/**板卷材料组别优先级、分选度**/
			if(pob.m_nStuffGroup=="25"||pob.m_nStuffGroup=="2C"||atoi(pob.m_strDegree)==4)
			{
				num++;
				a[1]=num;
				if(pob.m_nStuffGroup=="25")
					b[1]=C4.mypara.m_MG_a;
				else if(pob.m_nStuffGroup=="2C")
					b[1]=C4.mypara.m_MG_c;
				else
					b[1]=C4.mypara.m_MG_b;
			}
			else {a[1]=1;b[1]=60;}

			/**板卷厚度优先级**/
// 			if(pob.m_nThick<0.65)
// 			{
// 				num++;
// 				a[5]=num;
// 				b[5]=para.m_special_c;
// 			}
// 			else {a[5]=0;b[5]=0;}
// 			/**板卷特殊退火曲线优先级**/
// 			if(pob.m_strCurve=="11"||pob.m_strCurve=="12"||pob.m_strCurve=="13"||pob.m_strCurve=="34"||pob.m_strCurve=="35"||pob.m_strCurve=="36"||pob.m_strCurve=="66"||pob.m_strCurve=="67"||pob.m_strCurve=="68")
// 			{
// 				num++;
// 				a[4]=num;
// 				b[4]=para.m_special_b;
// 			}
// 			else {a[4]=0;b[4]=0;}
// 			/**板卷特殊出钢记号优先级**/
// 			if(pob.m_strOutmark=="DQ0240D1"||pob.m_strOutmark=="IP1240D1"||pob.m_strOutmark=="DU3340D1"||pob.m_strOutmark=="DT3480D1")
// 			{
// 				num++;
// 				a[3]=num;
// 				b[3]=para.m_special_a;
// 			}
// 			else {a[3]=0;b[3]=0;}
// 			if (a[3]==0&&a[4]==0&&a[5]==0)
// 			{
// 				num++;
// 				a[3]==num;b[3]=para.m_special_d;
// 			}
			/**板卷材料组别优先级**/
// 			if(pob.m_nStuffGroup=="25"||pob.m_nStuffGroup=="2C")
// 			{
// 				num++;
// 				a[2]=num;
// 				if(pob.m_nStuffGroup=="25")
// 					b[2]=para.m_MG_a;
// 				else
// 					b[2]=para.m_MG_c;
// 			}
// 			else {a[2]=0;b[2]=0;}
			/**板卷分选度优先级**/
			if(atoi(pob.m_strDegree)==4)
			{
				num++;
				a[1]=num;
				b[1]=C4.mypara.m_MG_b;
			}
			else {a[1]=0;b[1]=0;}
			if (a[2]==0&&a[1]==0)
			{
				num++;
				a[2]=num;
				b[2]=C4.mypara.m_MG_d;
			}
			/**板卷交货期优先级**/
			int A=pob.TimeDif(pob.m_strDate,DATA);
			a[0]=++num;
            /*************出口合同**************/
            if ((pob.m_strOrderNum.Mid(1,1)>="a"&&pob.m_strOrderNum.Mid(1,1)<="z")||(pob.m_strOrderNum.Mid(1,1)>="A"&&pob.m_strOrderNum.Mid(1,1)<="Z"))
            {
				if(A>13&&A<=17)          
				{
					if(pob.m_nWeight+C4.mypara.m_hetong_a2>=pob.m_nProcessLess)
						b[0]=15;
					else
                        b[0]=C4.mypara.m_data_a;
				}
				else if(A>17&&A<=20)     b[0]=C4.mypara.m_data_b;
				else if(A<=13)     
				{
					if(atoi(pob.m_strDate.Mid(4,2))<atoi(DATA.Mid(4,2)))
						b[0]=5;
					else if(pob.m_nWeight+C4.mypara.m_hetong_a2>=pob.m_nProcessLess)
						b[0]=22;
					else
						b[0]=C4.mypara.m_data_c;
				}
				else if(A>20&&A<=23)     b[0]=C4.mypara.m_data_d;
				else                     b[0]=C4.mypara.m_data_f;
            }
			/**********其它合同*************/
            else
			{
				bool monthend=false; //判断是否是月末合同
				if(pob.m_strDate.Mid(4,2)=="01"||pob.m_strDate.Mid(4,2)=="03"||pob.m_strDate.Mid(4,2)=="05"||pob.m_strDate.Mid(4,2)=="07"||pob.m_strDate.Mid(4,2)=="08"||pob.m_strDate.Mid(4,2)=="10"||pob.m_strDate.Mid(4,2)=="12")
				{
					if(pob.m_strDate.Mid(6,2)=="31")
						monthend=true;
				}
				else
				{
					if(pob.m_strDate.Mid(6,2)=="30")
						monthend=true;
				}
				if (monthend==true)//月合同
				{
					if(A>6&&A<=10)            
					{
						if(pob.m_nWeight+C4.mypara.m_hetong_a2>=pob.m_nProcessLess)
						    b[0]=15;
					    else
                            b[0]=C4.mypara.m_data_a;
					}
					else if(A>10&&A<=13)      b[0]=C4.mypara.m_data_b;
					else if(A<=6)             
					{
						if(atoi(pob.m_strDate.Mid(4,2))<atoi(DATA.Mid(4,2)))
						    b[0]=5;
						else if(pob.m_nWeight+C4.mypara.m_hetong_a2>=pob.m_nProcessLess)
						    b[0]=19;
					    else
						    b[0]=C4.mypara.m_data_b;
					}
					else if(A>13&&A<=16)      b[0]=C4.mypara.m_data_d;
					else                      b[0]=C4.mypara.m_data_e;
				}
				else//按周交货合同
				{
					if(A>8&&A<=12)            
					{
						if(pob.m_nWeight+C4.mypara.m_hetong_a2>=pob.m_nProcessLess)
						    b[0]=15;
					    else
                            b[0]=C4.mypara.m_data_a;
					}
					else if(A>12&&A<=13)      b[0]=C4.mypara.m_data_b;
					else if(A<=8)             
					{
						if(pob.m_nWeight+C4.mypara.m_hetong_a2>=pob.m_nProcessLess)
						    b[0]=24;
						else
							b[0]=C4.mypara.m_data_c;
					}
					else if(A>13&&A<=16)      b[0]=C4.mypara.m_data_d;
					else                      b[0]=C4.mypara.m_data_f;
				}

			}

			int mini=b[0];
			int minidex=0;
			for(int j=1;j<5;j++)
			{
				
				if(b[j]<mini&&(b[j]!=0))
				{
					mini=b[j];
					minidex=j;
				}
			}
			c[0][0]=num;
			c[1][0]=mini;
			int n=1;
			for(j=0;j<5;j++)
			{
				if(j!=minidex)
				{
					c[0][n]=a[j];
					c[1][n]=b[j];
					n++;
				}
			}
			obj+=c[1][0]*pow(0.835,c[0][0]-1)+c[1][1]*pow(0.835,c[0][1]-1)*0.01+c[1][2]*pow(0.835,c[0][2]-1)*0.01+c[1][3]*pow(0.835,c[0][3]-1)*0.01
				+c[1][4]*pow(0.835,c[0][4]-1)*0.01;
			return obj;
}

double CMyTS::Round(double x)
{
	double y;
    x=x+0.0005;   
    x=x*1000;   
    y=(long)x;   
    y=y/1000.0;
	return y;
}

void CMyTS::ReSet()
{
	float tempweight=0;
//	SetOrder(mylist,1);
	CStack temp1,temp2;
	CStack *virstack,*virstack1;
	int loop=Blist.GetCount();
	COb pob,pob1;
	int i,j,m,n;
    /***************************调整厚度匹配**********************************/
	for(i=0;i<loop;i++)
	{
		temp1=Blist.GetAt(Blist.FindIndex(i));
		virstack=new CStack;
		for(int l=0;l<4;l++)
		{
			if(temp1.coil[l].m_nOuter!=0)
				virstack->coil[l]=temp1.coil[l];
		}
		for(j=0;j<4;j++)
		{
			if(temp1.coil[j].m_nOuter!=0)
			{
				pob=temp1.coil[j];
				for(m=0;m<loop;m++)
				{
					if(m!=i)
					{
						temp2=Blist.GetAt(Blist.FindIndex(m));
						if(temp2.furnace.Fur_type=="EBB"||temp2.furnace.Fur_type=="EBS")
			                continue;
						virstack1=new CStack;
						for(int l=0;l<4;l++)
						{
			                if(temp2.coil[l].m_nOuter!=0)
				                virstack1->coil[l]=temp2.coil[l];
						}
						for(n=0;n<4;n++)
						{
							if(temp2.coil[n].m_nOuter!=0)
							{
								pob1=virstack1->coil[n];
								virstack->coil[j]=virstack1->coil[n];
								virstack1->coil[n]=pob;
								virstack->furnace=temp1.furnace;
								virstack->Coil_Num=temp1.Coil_Num;
								virstack1->furnace=temp2.furnace;
								virstack1->Coil_Num=temp2.Coil_Num;
                     			if(!CheckMatch(*virstack)||!CheckMatch(*virstack1)||virstack->SumWidth()>4700||virstack1->SumWidth()>4700||(GetC2(temp1)+GetOther(temp1)+GetC2(temp2)+GetOther(temp2)<GetC2(*virstack)+GetOther(*virstack)+GetC2(*virstack1)+GetOther(*virstack1)))
								{
								    virstack->coil[j]=pob;
								    virstack1->coil[n]=pob1;
								}
								else
								{
								    pob=temp2.coil[n];
								}
							}
								
						}
						if(GetC2(temp2)+GetC2(temp1)>GetC2(*virstack)+GetC2(*virstack1))
						{
							Blist.SetAt(Blist.FindIndex(m),*virstack1);
							Blist.SetAt(Blist.FindIndex(i),*virstack);
							if (GetC2(*virstack1)+GetC2(*virstack)==0)
							{
								break;
							}
							
						}
						else 
							delete virstack1;
					}
					
				}
			}
		}
		delete virstack;
	}

	/**************************调整平均装炉量********************************/
// 	for(i=0;i<loop;i++)
// 	{
// 		temp1=Blist.GetAt(Blist.FindIndex(i));
// 		if(temp1.SumWeight()>70)
// 			continue;
// 		tempweight=temp1.SumWidth();
// 		virstack=new CStack;
// 		for(int l=0;l<4;l++)
// 		{
// 			if(temp1.coil[l].m_nOuter!=0)
// 				virstack->coil[l]=temp1.coil[l];
// 		}
// 		for(j=0;j<4;j++)
// 		{
// 			if(temp1.coil[j].m_nOuter!=0)
// 			{
// 				pob=temp1.coil[j];
// 				for(m=0;m<loop;m++)
// 				{
// 					if(m!=i)
// 					{
// 						temp2=Blist.GetAt(Blist.FindIndex(m));
// 						if(temp2.furnace.Fur_type=="EBB"||temp2.furnace.Fur_type=="EBS")
// 			                continue;
// 						virstack1=new CStack;
// 						for(int l=0;l<4;l++)
// 						{
// 			                if(temp2.coil[l].m_nOuter!=0)
// 				                virstack1->coil[l]=temp2.coil[l];
// 						}
// 						for(n=0;n<4;n++)
// 						{
// 							if(temp2.coil[n].m_nOuter!=0)
// 							{
// 								pob1=virstack1->coil[n];
// 								virstack->coil[j]=virstack1->coil[n];
// 								virstack1->coil[n]=pob;
// 								virstack->furnace=temp1.furnace;
// 								virstack->Coil_Num=temp1.Coil_Num;
// 								virstack1->furnace=temp2.furnace;
// 								virstack1->Coil_Num=temp2.Coil_Num;
//                      			if(!CheckMatch(*virstack)||!(GetOther(temp1)+GetOther(temp2)>GetOther(*virstack)+GetOther(*virstack1))||!CheckMatch(*virstack1)||virstack->SumWidth()>4700||virstack1->SumWidth()>4700||(GetC2(temp1)+GetOther(temp1)+GetC2(temp2)+GetOther(temp2)<GetC2(*virstack)+GetOther(*virstack)+GetC2(*virstack1)+GetOther(*virstack1)))
// 								{
// 								    virstack->coil[j]=pob;
// 								    virstack1->coil[n]=pob1;
// 								}
// 								else
// 								{
// 								    pob=temp2.coil[n];
// 								}
// 							}
// 								
// 						}
// 						if(GetOther(temp1)+GetOther(temp2)>GetOther(*virstack)+GetOther(*virstack1))
// 						{
// //						    mylist.RemoveAt(mylist.FindIndex(m));
// //						    mylist.InsertBefore(mylist.FindIndex(m),*virstack1);
// 							Blist.SetAt(Blist.FindIndex(m),*virstack1);
// 							Blist.SetAt(Blist.FindIndex(i),*virstack);
// 							break;
// 						}
// 						else 
// 							delete virstack1;
// 					}
// 					
// 				}
// 			}
// 		}
// 		delete virstack;
//	}
}

int CMyTS::Swap4(CList<COb,COb> &list2,TempCoil *Change)//内部交换
{
	float tempweight=0;
//	SetOrder(mylist);
	CStack temp1,temp2;
	CStack *virstack,*virstack1;
	int loop=mylist.GetCount();
	COb pob,pob1;
	int i,j,m,n;
	int mm=0;
	int num=0;
	float InitiObj=GetObj(mylist);
	while(Change[mm].Coilnum[0]!="")
	{
		Change[mm].Coilnum[0]="";
		Change[mm].Coilnum[1]="";
		Change[mm].Coilnum[2]="";
		Change[mm].minus=0;
		Change[mm].Obj=0;
		mm++;
		if(mm>=6000)
			break;
	}
	for (i=0;i<loop;i++)
	{
		temp1=mylist.GetAt(mylist.FindIndex(i));
		virstack=new CStack;
		for(int l=0;l<4;l++)
		{
			if(temp1.coil[l].m_nOuter!=0)
				virstack->coil[l]=temp1.coil[l];
		}
		for(j=0;j<4;j++)
		{
			if(temp1.coil[j].m_nOuter!=0)
			{
				pob=temp1.coil[j];
				for(m=0;m<loop;m++)
				{
					if(m!=i)
					{
						temp2=mylist.GetAt(mylist.FindIndex(m));
						if(temp2.furnace.Fur_type=="EBB"||temp2.furnace.Fur_type=="EBS")
			                continue;
						virstack1=new CStack;
						for(int l=0;l<4;l++)
						{
			                if(temp2.coil[l].m_nOuter!=0)
				                virstack1->coil[l]=temp2.coil[l];
						}
						for(n=0;n<4;n++)
						{
							if(temp2.coil[n].m_nOuter!=0)
							{
								pob1=virstack1->coil[n];
								virstack->coil[j]=virstack1->coil[n];
								virstack1->coil[n]=pob;
								virstack->furnace=temp1.furnace;
								virstack->Coil_Num=temp1.Coil_Num;
								virstack1->furnace=temp2.furnace;
								virstack1->Coil_Num=temp2.Coil_Num;
								if(!CheckMatch(*virstack)||!CheckMatch(*virstack1)||virstack->SumWidth()>4700||virstack1->SumWidth()>4700)
								{
								    virstack->coil[j]=pob;
								    virstack1->coil[n]=pob1;
								}
								else
								{
								    Change[num].Coilnum[0]=temp1.coil[j].m_strCoilNum;
									Change[num].Coilnum[1]=temp2.coil[n].m_strCoilNum;
									Change[num].Obj=InitiObj+GetC1(temp1)+GetC2(temp1)-GetOther(temp1)-GetC1(*virstack)-GetC2(*virstack)+GetOther(*virstack)-GetC1(temp2)-GetC2(temp2)-GetOther(temp2)+GetC1(*virstack1)+GetC2(*virstack1)+GetOther(*virstack1);
									num++;
									virstack->coil[j]=pob;
								    virstack1->coil[n]=pob1;
									if(num>=6000)
										break;
								}
								
							}
						}
						delete virstack1;
					}
					if(num>=6000)
						break;
				}
			}
			if(num>=6000)
				break;
		}
		delete virstack;
		if(num>=6000)
            break;
	}
	return num;
}

void CMyTS::ReSetmylist()
{
	mylist.RemoveAll();
	int num=InSerachList.GetCount();
	for(int i=0;i<num;i++)
	{
		CStack ts=InSerachList.GetAt(InSerachList.FindIndex(i));
		mylist.AddTail(ts);
	}
}

int CMyTS::SwapTS()//用于整垛交换
{
	CMakeStack Make;
	int para[8];
	para[0]=Uncoil->GetTotal();
	para[1]=1;
	para[2]=1;
	para[3]=1;
	para[4]=1;
	para[5]=0;
	para[6]=0;
	para[7]=0;
	float tsobjet=0;
//	CStack tack;
	CStack ts;
	float TotalWeight=0;
	int index=0;
	for(int j=0;j<Uncoil->GetTotal();j++)
		Uncoil->GetObject(j)->num=j;
	for(int i=0;i<Uncoil->GetTotal();i++)
	{
//		tack=new CStack;
		CStack tack;
		Make.AssembleStove(para,Uncoil,&tack,i);
		if((tack.SumWeight()>=70||tack.SumWidth()>=3800)&&CheckMatch(tack))
		{
			if(ts.coil[0].m_nOuter==0)
			{
				ts=tack;
				tsobjet=GetC1(ts)+GetC2(ts)+GetOther(ts);
			}
			else if((-GetC1(ts)-GetC2(ts)+GetOther(ts)<-GetC1(tack)-GetC2(tack)+GetOther(tack)))
			{
				ts=tack;
				tsobjet=-GetC1(ts)-GetC2(ts)+GetOther(ts);
			}
		}
//		delete tack;
	}
	float objet=0;
	index=0;
	for(int i=0;i<mylist.GetCount();i++)
	{
		CStack temp=mylist.GetAt(mylist.FindIndex(i));
		if(1)
		{
			if(-GetC1(temp)-GetC2(temp)+GetOther(temp)<objet)
			{
				objet=-GetC1(temp)-GetC2(temp)+GetOther(temp);
				index=i;
			}
		}
	}
	if(objet<tsobjet&&tsobjet!=0)
	{
		CStack tstack;
		for(int i=0;i<4;i++)
		{
			if(ts.coil[i].m_nOuter!=0)
			{
				int dex=Uncoil->FindCoil(ts.coil[i].m_strCoilNum,NULL);
				delete Uncoil->GetObject(dex);	
				Uncoil->Del(dex);
//				tstack.coil[i]=ts.coil[i];
//				tstack.Coil_Num++;
			}
		}
		tstack=ts;
		if(tstack.SumWeight()>=99&&tstack.outersign==false)
			tstack.furnace.Fur_type=tstack.furnace.Fur_type+"S";
		else
			tstack.furnace.Fur_type=tstack.furnace.Fur_type+"B";
 		CStack temp1=mylist.GetAt(mylist.FindIndex(index));
 		for(int i=0;i<4;i++)
 		{
 			if (temp1.coil[i].m_nOuter!=0)
 			{
 				COb *pob=new COb(temp1.coil[i]);
 				Uncoil->AddItem(pob);
 			}
 		}
		mylist.RemoveAt(mylist.FindIndex(index));
		mylist.AddTail(tstack);
	}
	if(GetObj(mylist)>BestC.Obj)
	{
		Blist.RemoveAll();
		CStack temp;
		POSITION pos=mylist.GetHeadPosition();
	    int loop=mylist.GetCount();
		for(int i=0;i<loop;i++)
		{
			temp=mylist.GetNext(pos);
			Blist.AddTail(temp);
		}
		BestC.Obj=GetObj(mylist);
	}
	return 1;
/*	CList<COb,COb> list2;
	CList<CStack,CStack> VDS_mylist;
	int loop=mylist.GetCount();
	int n=0;
	int counter=0;
	for(int m=0;m<Uncoil->GetTotal();m++)
	{
		COb pob=Uncoil->GetObject(m);
		list2.AddTail(pob);
	}
// 	for(int i=0;i<loop;i++)
// 	{
// 		CStack ts=mylist.GetAt(mylist.FindIndex(i));
// 		ts.nIndex=n;
// 		n++;
// 		ts.sym=true;
// 		VDS_mylist.AddTail(ts);
// 	}
	/****************将板卷放进虚拟炉子中*************************/
/*	bool curve,thick,markflag;
	while(list2.GetCount()!=0)
	{
		int num=0;
		CStack ts;
		COb pob=list2.GetHead();
		ts.coil[num]=pob;
		num++;
		list2.RemoveHead();
//		Getlist(list2,ts);
		int j=0;
		int height=0;
		while(j<list2.GetCount())
		{
			COb pob1=list2.GetAt(list2.FindIndex(j));
			curve=ts.CurveMatch(ts.coil[0],pob1,1,5);
		    thick=ts.ThickMatch(&pob1,6);
		    if(curve&&thick&&height<4700)
			{
				height+=pob1.m_nWidth;
			    ts.coil[num]=pob1;
				num++;
				list2.RemoveAt(list2.FindIndex(j));
			}
		    else if(ts.MixMatch(pob1,0)&&height<4700)
			{
			    ts.coil[num]=pob1;
				height+=pob1.m_nWidth;
				num++;
				list2.RemoveAt(list2.FindIndex(j));
			}
			else
				j++;
			if(num==4||height>=4700)
				break;
		}
		ts.sym=false;
		ts.nIndex=n;
		ts.Coil_Num=num;
		n++;
		VDS_mylist.AddTail(ts);
	}
	int loop_out=VDS_mylist.GetCount();
	POSITION pos=VDS_mylist.GetHeadPosition();
	for(int i=0;i<loop_out;i++)
	{
		CStack ts=VDS_mylist.GetAt(pos);
		CStack virstack=ts;
		if(ts.Coil_Num==2)
		{
			POSITION pos_in=mylist.GetHeadPosition();
			for(int j=0;j<loop;j++)
			{
				CStack ts_in=mylist.GetAt(pos_in);
				for(int n=0;n<XN;n++)
				{
					if(ts_in.coil[n].m_nOuter!=0)
					{
						virstack.coil[2]=ts_in.coil[n];
						if(CheckMatch(virstack)&&virstack.SumWidth()<4700)
						{
							if(GetC1(virstack)+GetC2(virstack)+GetOther(virstack)-60*3<GetC1(ts_in)+GetC2(ts_in)+GetOther(ts_in)-ts_in.Coil_Num*60)
								int a=GetC1(virstack)+GetC2(virstack)+GetOther(virstack)-60*3<GetC1(ts_in)+GetC2(ts_in)+GetOther(ts_in)-ts_in.Coil_Num*60;
						}
					}
				}
				mylist.GetNext(pos_in);
			}
		}
		VDS_mylist.GetNext(pos);
	}
	return 1;*/
}

bool CMyTS::CheckYuliu(CStack ts)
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

void CMyTS::Transition(COb *pob,int tn)
{
	mylist.RemoveAll();
	CStack ts;
	for(int i=0;i<Blist.GetCount();i++)
	{
		ts=Blist.GetAt(Blist.FindIndex(i));
		mylist.AddTail(ts);
	}
	while(Uncoil->GetTotal()!=0)
	{
		delete Uncoil->GetObject(Uncoil->GetTotal()-1);
		Uncoil->Del(Uncoil->GetTotal()-1);
	}
	CStack tt;
	for(int k=0;k<tn;k++)
	{
		BOOL aa;
		aa=FALSE;
        for(int i=0;i<Blist.GetCount();i++)
		{
			for(int j=0;j<XN;j++)
			{         
				if(Blist.GetAt(Blist.FindIndex(i)).coil[j].m_nOuter!=0)
				{      //产生使用钢卷链表
					
					CString aaa1=Blist.GetAt(Blist.FindIndex(i)).coil[j].m_strCoilNum;
					if(pob[k].m_strCoilNum==Blist.GetAt(Blist.FindIndex(i)).coil[j].m_strCoilNum)
					{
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
			Uncoil->AddItem(pob[k]);
		}
	 }
}

void CMyTS::SwapOneToTwo() //交货期优先级时用一个未排21换两个已排41
{
	int loop=Blist.GetCount();
	int index1,index2,index; //第一个41的标号,第二个41的标号,虚拟垛编号
	for(int i=0;i<loop;i++)
	{
		index=0;
		index1=37;
		index2=37;
		CStack *virstack=new CStack;
		CStack ts=Blist.GetAt(Blist.FindIndex(i));
		virstack->furnace.Fur_type=ts.furnace.Fur_type;
		virstack->Coil_Num=3;
		if(ts.Coil_Num==4)
		{
			for(int j=0;j<XN;j++)
			{	
				if(ts.coil[j].PRI==41&&index1==37)
					index1=j;
				else if(ts.coil[j].PRI==41&&index1!=37)
					index2=j;
				else if(ts.coil[j].PRI==21)
				{
					virstack->coil[index]=ts.coil[j];
					index++;
				}
			}
			if(index1!=37&&index2!=37&&index==2)
			{
				Getlist(Uncoil,ts);
				int loop1=templist.GetTotal();
				for(int k=0;k<loop1;k++)
				{
					virstack->coil[index]=templist.GetObject(k);
					if(CheckMatch(*virstack)&&(virstack->SumWeight()>=70||virstack->SumWidth()>=3800)&&virstack->coil[index].PRI==21)
					{
						Blist.SetAt(Blist.FindIndex(i),*virstack);
						break;
					}
				}
		}
		}
		delete virstack;
	}
}

void CMyTS::VDS(CMyList *ulist)
{
	CList<COb,COb> list2;
	FILE *fp;
	if((fp=fopen("VDS1.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	for(int m=0;m<ulist->GetTotal();m++)
	{
		COb pob=ulist->GetObject(m);
		list2.AddTail(pob);
	}
	CList<CStack,CStack> VDS_mylist;
	CList<CStack,CStack> VDS_mylistcopy;
	COb pob;
	pob.SetCoilNum("00000000");
	int loop=mylist.GetCount();
	int n=0;
	int counter=0;
	for(int i=0;i<loop;i++)
	{
		CStack ts=mylist.GetAt(mylist.FindIndex(i));
		counter+=ts.Coil_Num;
		if(ts.Coil_Num<4) //放入虚拟板卷
		{
			ts.coil[3]=pob;
		}
		ts.nIndex=n;
		n++;
		ts.sym=true;
		VDS_mylist.AddTail(ts);
		VDS_mylistcopy.AddTail(ts);
	}
	/****************将板卷放进虚拟炉子中*************************/
	int a=GetObj(VDS_mylist);
	bool curve,thick,markflag;
	while(list2.GetCount()!=0)
	{
		int num=0;
		CStack ts;
		COb pob=list2.GetHead();
		ts.coil[num]=pob;
		num++;
		list2.RemoveHead();
//		Getlist(list2,ts);
		int j=0;
		int height=0;
		while(j<list2.GetCount())
		{
			COb pob1=list2.GetAt(list2.FindIndex(j));
			curve=ts.CurveMatch(ts.coil[0],pob1,1,5);
		    thick=ts.ThickMatch(&pob1,6);
		    markflag=ts.Specmark(ts.coil[0],pob1);
		    if(curve&&thick&&markflag&&height<4700)
			{
				height+=pob1.m_nWidth;
			    ts.coil[num]=pob1;
				num++;
				list2.RemoveAt(list2.FindIndex(j));
			}
		    else if(ts.MixMatch(pob1,0)&&height<4700)
			{
			    ts.coil[num]=pob1;
				height+=pob1.m_nWidth;
				num++;
				list2.RemoveAt(list2.FindIndex(j));
			}
			else
				j++;
			if(num==4||height>=4700)
				break;
		}
		ts.sym=false;
		ts.nIndex=n;
		n++;
		VDS_mylist.AddTail(ts);
		VDS_mylistcopy.AddTail(ts);
	}
	for(int i=0;i<VDS_mylist.GetCount();i++)
	{
		CStack ts=VDS_mylist.GetAt(VDS_mylist.FindIndex(i));
		for(int j=0;j<XN;j++)
		{
			if(ts.coil[j].m_strCoilNum!="")
				fprintf(fp,"%s\n",ts.coil[j].m_strCoilNum);
		}
		fprintf(fp,"%d\n",ts.nIndex);
		fprintf(fp,"\n");
	}
	fclose(fp);
	CList<CVDS_NODE,CVDS_NODE> NodeList;
	DynaSearch(VDS_mylist,NodeList,VDS_mylistcopy);
	if(VDS_mylist.GetCount()!=0)
		VDS_mylist.RemoveAll();
	if(NodeList.GetCount()!=0)
		NodeList.RemoveAll();
}

void CMyTS::DynaSearch(CList<CStack,CStack> &VDS_mylist,CList<CVDS_NODE,CVDS_NODE> &NodeList,CList<CStack,CStack> &VDS_copymylist)
{
	FILE *fp;
	if((fp=fopen("VDS.txt","wt+"))==NULL)
	{
		printf("Cannot open file strike any key exit!");
		exit(1);
	}
	float best_cost=-1000000;
	CList<CVDS_NODE,CVDS_NODE> BestSwap;
	float Initi=GetObj(mylist);
	mini_index=0;
	mini_cost=-100000;
	int loop=VDS_mylist.GetCount();
	POSITION pos;
	pos=VDS_mylist.GetHeadPosition();
	while(pos)
	{
		CStack ts=VDS_mylist.GetHead(); 
		VDS_mylist.RemoveHead();              //在VDS_mylist中清除
		CVDS_NODE parent_node;  //头结点什么都没有
		parent_node.nStack_left.AddTail(ts);
		GetStackList(VDS_mylist,ts,&parent_node); 
		int cycle=nodelist.GetCount();
		
		for(int i=0;i<cycle;i++)
		{
			NodeList.RemoveAll();   //清除节点链表
		    node_num=0;             //各个节点在链表中的标号
		
	    	parent_node.nIndex=node_num; //头结点在链表中的标号
		    CStack fts=nodelist.GetAt(nodelist.FindIndex(i));
    		parent_node.CurrentStack=fts;
	    	parent_node.nCurrebt_Stack=fts.nIndex;
//   		if(parent_node.CurrentStack.sym==false)
// 	    		continue;
		
    		int nparentnum=node_num; 
    		node_num++;                           
//	    	GetStackList(VDS_mylist,ts,&parent_node); //获得可以与ts匹配的炉子
//	    	parent_node.CurrentStack=FindFirststack(parent_node.nStack_left);
		    parent_node.fcost=0;
	    	CList<CVDS_NODE,CVDS_NODE> Temp; 
    		NodeList.AddTail(parent_node);
    		Temp.AddTail(parent_node);
	    	Search_index=0;
    		Search_Tree(Temp,nparentnum,NodeList,parent_node.nStack_left,Initi);
    		if(mini_cost>best_cost&&Round(mini_cost)!=0)
			{
 		    	if(BestSwap.GetCount()!=0)
 			    	BestSwap.RemoveAll();
       		    CVDS_NODE tempnode;
     		    tempnode=NodeList.GetAt(NodeList.FindIndex(mini_index));
 	    	    BestSwap.AddTail(tempnode);
 	    	    while(tempnode.nIndex!=0)
				{
 			        tempnode=NodeList.GetAt(NodeList.FindIndex(tempnode.parentnode));
    			    BestSwap.AddHead(tempnode);
				}
 	    		best_cost=mini_cost;
			}
    		if(mini_cost+Initi-BestC.Obj>0-0.5)
			{
 		    	printf("VDS1 is :%f\n",mini_cost+Initi);
 		    	is_update=true;
 	    		break;
			}
		}
		if(is_update)
			break;
		parent_node.nStack_left.RemoveAll();
		pos=VDS_mylist.GetHeadPosition();
	}
// 	for(int i=0;i<VDS_mylist.GetCount();i++)
// 	{
// 		NodeList.RemoveAll();
// 		node_num=0;
// 		CVDS_NODE parent_node;
// 		parent_node.nCurrebt_Stack=i;  //设第一个交换的炉子
// 		for(int j=0;j<VDS_mylist.GetCount();j++)
// 		{
// 			CStack tack=VDS_mylist.GetAt(VDS_mylist.FindIndex(j));
// 			parent_node.Rlist.AddTail(tack);
// 		}
// 		parent_node.nIndex=node_num;
// 		NodeList.AddTail(parent_node);
// 		CStack ts=VDS_mylist.GetAt(VDS_mylist.FindIndex(i));
// 		parent_node.CurrentStack=ts;
// 		parent_node.fcost=0;
// 		int nparentnum=node_num; //记录父节点在链表中的位置
// 		node_num++;
// 		GetStackList(VDS_mylist,ts,&parent_node); //获得可以匹配的炉子号
// 		CList<CVDS_NODE,CVDS_NODE> Temp;
// 		Temp.AddTail(parent_node);
// 		Search_index=0;
// 		Search_Tree(Temp,nparentnum,NodeList,VDS_mylist,Initi);
// 		/*寻找最小费用解*/
// 		if(mini_cost<best_cost)
// 		{
// 			if(BestSwap.GetCount()!=0)
// 				BestSwap.RemoveAll();
// 		    CVDS_NODE tempnode;
// 		    tempnode=NodeList.GetAt(NodeList.FindIndex(mini_index));
// 		    BestSwap.AddTail(tempnode);
// 		    while(tempnode.nIndex!=0)
// 			{
// 			    tempnode=NodeList.GetAt(NodeList.FindIndex(tempnode.parentnode));
// 			    BestSwap.AddHead(tempnode);
// 			}
// 			best_cost=mini_cost;
// 		}
// 		if(mini_cost+Initi-BestC.Obj<0-0.5)
// 		{
// 			printf("VDS1 is :%f\n",mini_cost+Initi);
// 			is_update=true;
// 			break;
// 		}
// 	}
	/*得到最终解*/
	for(int i=0;i<BestSwap.GetCount()-1;i++)
	{
		CVDS_NODE node=BestSwap.GetAt(BestSwap.FindIndex(i));
		CVDS_NODE nextnode=BestSwap.GetAt(BestSwap.FindIndex(i+1));
//		if(node.parentnode>=0)
//		{
			int num=-1;
			int num1=-1;
			POSITION pos=VDS_copymylist.FindIndex(node.nCurrebt_Stack);
			POSITION pos1=VDS_copymylist.FindIndex(nextnode.nCurrebt_Stack);
			CStack ts=VDS_copymylist.GetAt(pos);
			CStack ts1=VDS_copymylist.GetAt(pos1);
			for(int c=0;c<XN;c++)
			{
				if((ts.coil[c].m_strCoilNum==nextnode.coilnum[0]||ts.coil[c].m_strCoilNum==nextnode.coilnum[1])&&ts.coil[c].m_strCoilNum!="")
					num=c;
				if((ts1.coil[c].m_strCoilNum==nextnode.coilnum[0]||ts1.coil[c].m_strCoilNum==nextnode.coilnum[1])&&ts.coil[c].m_strCoilNum!="")
					num1=c;
			}
			if(num!=-1&&num1!=-1)
			{
				COb pob=VDS_copymylist.GetAt(pos).coil[num];
				VDS_copymylist.GetAt(pos).coil[num]=VDS_copymylist.GetAt(pos1).coil[num1];
				VDS_copymylist.GetAt(pos1).coil[num1]=pob;
			}
			if(num==-1||num1==-1)
				int my=0;
//		}l

	}
	for(int i=0;i<BestSwap.GetCount();i++)
	{
		CVDS_NODE node=BestSwap.GetAt(BestSwap.FindIndex(i));
		if(node.coilnum[0]=="00000000"||node.coilnum[1]=="00000000")
			int a=0;
		fprintf(fp,"%d	%d	%d	%s	%s\n",node.nIndex,node.parentnode,node.nCurrebt_Stack,node.coilnum[0],node.coilnum[1]);
	}

	while(Uncoil->GetTotal()!=0)
	{
		delete Uncoil->GetObject(Uncoil->GetTotal()-1);
		Uncoil->Del(Uncoil->GetTotal()-1);
	}
	mylist.RemoveAll();
	if(is_update==true)
	{
		Blist.RemoveAll();
	}
	for(int i=0;i<VDS_copymylist.GetCount();i++)
	{
		CStack ts=VDS_copymylist.GetAt(VDS_copymylist.FindIndex(i));
		if(ts.coil[3].m_nOuter!=0)
			ts.Coil_Num=4;
		else
			ts.Coil_Num=3;
	    if(ts.sym==true)
		{
			mylist.AddTail(ts);
			if(is_update)
				Blist.AddTail(ts);
		}
		else
		{
			for(int j=0;j<XN;j++)
			{
				if(ts.coil[j].m_nOuter!=0)
				{
					COb *pob=new COb(ts.coil[j]);
					Uncoil->AddItem(pob);
				}
			}
		}
	}
	float cost=GetObj(mylist);
	printf("VDS is :%f\n",cost);
	if(cost>BestC.Obj)
	{
		BestC.Obj=cost;
	}
// 	int a=GetObj(l);
// 
// 	for(i=0;i<l.GetCount();i++)
// 	{
// 		CStack ts=l.GetAt(l.FindIndex(i));
// 		for(int j=0;j<XN;j++)
// 		{
// 			if(ts.coil[j].m_strCoilNum!="")
// 				fprintf(fp,"%s\n",ts.coil[j].m_strCoilNum);
// 		}
// 		fprintf(fp,"%d\n",ts.nIndex);
// 		fprintf(fp,"\n");
// 	}
	fclose(fp);
	if(BestSwap.GetCount()!=0)
		BestSwap.RemoveAll();
}

void CMyTS::GetStackList(CList<CStack,CStack> &VDS_mylist,CStack ts,CVDS_NODE *parent_node)
{
	nodelist.RemoveAll();
	nodelist.AddTail(ts);
	int k=0;
	int loop=VDS_mylist.GetCount();
	POSITION pos=VDS_mylist.GetHeadPosition();
	while(k<loop)
	{
		CStack myts=VDS_mylist.GetAt(pos);
		if(ts.nIndex!=myts.nIndex&&myts.coil[0].CurveMatch(ts.coil[0]))
		{
			parent_node->nStack_left.AddTail(myts);
			nodelist.AddTail(myts);
			POSITION pos1=pos;
			VDS_mylist.GetNext(pos1);
			VDS_mylist.RemoveAt(pos);
			pos=pos1;
			loop--;
		}
		else
		{
			VDS_mylist.GetNext(pos);
			k++;
		}
	}
}

void CMyTS::Search_Tree(CList<CVDS_NODE,CVDS_NODE> &ParentList, int nparentnum,CList<CVDS_NODE,CVDS_NODE> &NodeList,CList<CStack,CStack> &VDS_mylist,float Initi)
{
    CVDS_NODE parent_node;
	CList<CStack,CStack> tempstack; //用于记录每个节点的当前炉子
	bool flag=false;  //判断是否是第一个交换
	POSITION parent_pos=ParentList.GetHeadPosition();
	CList<CVDS_NODE,CVDS_NODE> Temp;
	for(int c=0;c<ParentList.GetCount();c++)
	{
		CVDS_NODE parent_node=ParentList.GetAt(parent_pos);
    	int loop=parent_node.nStack_left.GetCount();
//	    POSITION pos1=parent_node.nStack_left.GetHeadPosition();
		nparentnum=parent_node.nIndex;
//	    for(int i=0;i<loop;i++)
//		{
		    CStack ts1=parent_node.CurrentStack;
		    POSITION pos2=parent_node.nStack_left.GetHeadPosition();
		    for(int j=0;j<loop;j++)
			{
			    CStack ts2=parent_node.nStack_left.GetAt(pos2);
			    CStack virstack1,virstack2;
			    virstack1=ts1;
			    virstack2=ts2;
				if(ts1.nIndex==ts2.nIndex)
				{
					parent_node.nStack_left.GetNext(pos2);
					continue;
				}
			    for(int m=0;m<4;m++)
				{
				    if(virstack1.coil[m].m_strCoilNum=="")
					    continue;
				    else
					{
					    for(int n=0;n<4;n++)
						{
						    if((ts1.sym==false&&ts2.sym==false)||(ts1.sym==true&&ts2.sym==true&&(ts1.coil[n].m_strCoilNum=="00000000"&&ts2.coil[m].m_strCoilNum=="00000000"))||ts2.coil[n].m_strCoilNum=="00000000"||ts2.coil[n].m_strCoilNum=="")
							    continue;
						    COb pob;
					        pob=virstack2.coil[n]; //Exchange the coil
					        virstack2.coil[n]=virstack1.coil[m];
					        virstack1.coil[m]=pob;
					        virstack1.furnace=ts1.furnace;
					        virstack1.Coil_Num=ts1.Coil_Num;
					        virstack2.furnace=ts2.furnace;
					        virstack2.Coil_Num=ts2.Coil_Num;
						    if((!virstack1.sym||CheckMatch(virstack1))&&(!virstack2.sym||CheckMatch(virstack2))&&((!virstack1.sym||virstack1.SumWidth()<4700))&&((!virstack2.sym||virstack2.SumWidth()<4700)))
							{
							    CVDS_NODE node;  //产生一个新的节点
					    	    node.parentnode=nparentnum;  //记录父节点的位置
//						        node.nCurrebt_Stack[0]=ts1.nIndex;//记录当前交换炉子的标号
							    node.nCurrebt_Stack=ts2.nIndex;
						        node.coilnum[0]=ts1.coil[m].m_strCoilNum; //记录ts交换的中交换的板卷号
						        node.coilnum[1]=ts2.coil[n].m_strCoilNum; //记录ts1中交换的板卷号
								node.CurrentStack=virstack2;
						    	
								if((!ts1.sym)&&(virstack1.coil[m].m_strCoilNum=="00000000"))
									virstack1.coil[m].m_strCoilNum="";
								if((!ts2.sym)&&(virstack2.coil[n].m_strCoilNum=="00000000"))
									virstack2.coil[n].m_strCoilNum="";
//								node.nStack_left.AddTail(virstack1);
//								node.nStack_left.AddTail(virstack2);

								float my=0;
// 						        if(((ts1.coil[m].m_strCoilNum=="00000000"&&ts1.sym==true)||(ts2.coil[n].m_strCoilNum=="00000000"&&ts2.sym==true))&&(ts1.sym!=ts2.sym&&ts2.coil[n].m_strCoilNum!=ts1.coil[m].m_strCoilNum))
// 							        my=60;
						
						        float cost=0-ts1.sym*(-GetC1(ts1)-GetC2(ts1)+GetOther(ts1))-ts2.sym*(-GetC1(ts2)-GetC2(ts2)+GetOther(ts2))
							       +virstack1.sym*(-GetC1(virstack1)-GetC2(virstack1)+GetOther(virstack1))+virstack2.sym*(-GetC1(virstack2)-GetC2(virstack2)+GetOther(virstack2));
						        float a1=ts1.sym*(-GetC1(ts1)-GetC2(ts1)+GetOther(ts1));
								float a2=ts2.sym*(-GetC1(ts2)-GetC2(ts2)+GetOther(ts2));
								float a3=virstack1.sym*(-GetC1(virstack1)-GetC2(virstack1)+GetOther(virstack1));
								float a4=virstack2.sym*(-GetC1(virstack2)-GetC2(virstack2)+GetOther(virstack2));
								node.fcost=parent_node.fcost+cost;

								if(flag==false)
								{
							        Temp.AddHead(node);
									tempstack.AddHead(ts2);
							        flag=true;
								}
						        else
								{
							        for(int k=0;k<Temp.GetCount();k++)  //找到前100名加到链表中
									{
							            float maxcost=Temp.GetHead().fcost;
							            float minicost=Temp.GetTail().fcost; 
							            if(cost>=maxcost)
										{
// 											int stack_num=parent_node.nStack_left.GetCount(); 
//             								POSITION stack_pos=parent_node.nStack_left.GetHeadPosition();
// 			            			        for(int c=0;c<stack_num;c++)
// 											{
// 	            				    		    CStack left=parent_node.nStack_left.GetAt(stack_pos);
// 				            	    		    if(left.nIndex!=ts1.nIndex&&left.nIndex!=ts2.nIndex)
// 					            			    node.nStack_left.AddTail(left);
// 							        	    	parent_node.nStack_left.GetNext(stack_pos);
// 											}
											tempstack.AddHead(ts2);
								            Temp.AddHead(node);
								            if(Temp.GetCount()>7)
											{
									            Temp.RemoveTail();
												tempstack.RemoveTail();
											}
									        break;
							        	//删除一个
										}
							            else if(cost<=minicost)
										{
							             	break;
										}
							            else if(1)//Round(cost)!=0
										{
// 											int stack_num=parent_node.nStack_left.GetCount(); 
//             								POSITION stack_pos=parent_node.nStack_left.GetHeadPosition();
// 			            			        for(int c=0;c<stack_num;c++)
// 											{
// 	            				    		    CStack left=parent_node.nStack_left.GetAt(stack_pos);
// 				            	    		    if(left.nIndex!=ts1.nIndex&&left.nIndex!=ts2.nIndex)
// 					            			    node.nStack_left.AddTail(left);
// 							        	    	parent_node.nStack_left.GetNext(stack_pos);
// 											}
					        			    POSITION pos=Temp.FindIndex(k);
											POSITION temppos=tempstack.FindIndex(k);
							        	    float cost_l=Temp.GetAt(pos).fcost;
								            float cost_r=Temp.GetAt(Temp.FindIndex(k+1)).fcost;
								            if(cost<=cost_l&&cost>=cost_r&&Round(cost)!=0)
											{
// 									parent_node.childnode.AddTail(node_num);
//             						NodeList.SetAt(NodeList.FindIndex(nparentnum),parent_node);
												tempstack.InsertAfter(temppos,ts2);
								            	Temp.InsertAfter(pos,node);
							        		    if(Temp.GetCount()>7)
												{
													tempstack.RemoveTail();
									                Temp.RemoveTail();
												}
									//删除一个
											}
							      		break;
										}
									}
								}
								node.Rlist.RemoveAll();
				        		node.nStack_left.RemoveAll();
				        		node.childnode.RemoveAll();
							}//判断交换合理
							pob=virstack2.coil[n];
					        virstack2.coil[n]=virstack1.coil[m];
					        virstack1.coil[m]=pob;
						} //第二个炉子
					} //可以搜索交换
				}//第1个炉子
				parent_node.nStack_left.GetNext(pos2);
			}
//			parent_node.nStack_left.GetNext(pos1);
//		}//总循环
		parent_node.Rlist.RemoveAll();
		parent_node.nStack_left.RemoveAll();
		parent_node.childnode.RemoveAll();
		ParentList.GetNext(parent_pos);
	}
	int loop=Temp.GetCount();
	POSITION pos=Temp.GetHeadPosition();
	for(int i=0;i<loop;i++)
	{
//		POSITION temppos=tempstack.FindIndex(i);
		
	    CVDS_NODE node=Temp.GetAt(pos);
		int index=node.CurrentStack.nIndex;
		CVDS_NODE parent=NodeList.GetAt(NodeList.FindIndex(node.parentnode));
		int index1=parent.CurrentStack.nIndex;
		int stack_num=parent.nStack_left.GetCount(); 
		POSITION stack_pos=parent.nStack_left.GetHeadPosition();
        for(int c=0;c<stack_num;c++)
		{
   		    CStack left=parent.nStack_left.GetAt(stack_pos);
   		    if(left.nIndex!=index&&left.nIndex!=index1)
			{
		        node.nStack_left.AddTail(left);
				Temp.GetAt(pos).nStack_left.AddTail(left);
			}
   	    	parent.nStack_left.GetNext(stack_pos);
		}
		node.nIndex=node_num;
		Temp.GetAt(pos).nIndex=node_num;
	    NodeList.AddTail(node);
	    parent_node.childnode.AddTail(node_num);
        NodeList.GetAt(NodeList.FindIndex(nparentnum)).childnode.AddTail(node_num);
	    node_num++;
		node.Rlist.RemoveAll();
		node.nStack_left.RemoveAll();
		node.childnode.RemoveAll();
		if(node.fcost>mini_cost)
		{
			mini_cost=node.fcost;
			mini_index=node.nIndex;
		}
		Temp.GetNext(pos);
	}
    Search_index++;
	if(Temp.GetCount()==0||mini_cost+Initi>BestC.Obj||Search_index>=5)//||mini_cost<-1
		return;
	Search_Tree(Temp,0,NodeList,VDS_mylist,Initi);
//	MakeOrder();
	if(Temp.GetCount()!=0)
	    Temp.RemoveAll();

}

void CMyTS::DynamicPro(COb *pob)
{
// 	long num1=200000;
// 	float **p=new float *[num1];
// 	for(long mm=0;mm<num1;mm++)
// 	  p[mm]=new float[2];
// 	for(int m=0;m<235;m++)
// 		pob[m].flag=0;
// 	int head[300+2];
// 	float *price;
// 	int Col_numb=mylist.GetCount();
// 	price=new float[Col_numb+1];
// 	double cost;
// 	int *sequence;
// 	bool flag=false;
// 	sequence=new int[Col_numb+1];
// 	Set_wsequence(sequence);
// 	for(int k=1;k<100;k++)
// 	{
// 		int a=0;
// 		for(int i=1;i<=Col_numb;i++)
// 		{
// 			price[i]=0-(C2[i][sequence[k]]-60-0.5*pob[i].w-0.03*pob[i].h+C1[i][1]);
// 			if(sequence[k]==i)
// 				price[i]=price[i]-num1;
// 			if(price[i]<0)
// 				price[i]=1;
// 
// 		}
// 		tempfur=new furnace;
//         Knapsack(p,head,i,price,sequence[k]);
// 		cost=traceback(p,head,dual_vars,tempfur,sequence[k],price);
// // 		if(cost>(double)EPS2)
// // 		{
// // 			break;
// // 		}
// 	}
// 	delete []sequence;
// 	for(mm=0;mm<num1;mm++)
// 		delete []p[mm];
// 	delete []p;
}

CStack CMyTS::FindFirststack(CList <CStack,CStack> &findlist)
{
	float minicost=100000;
	CStack minitack;
    	int loop=findlist.GetCount();
	    POSITION pos1=findlist.GetHeadPosition();
	    for(int i=0;i<loop;i++)
		{
		    CStack ts1=findlist.GetAt(pos1);
		    POSITION pos2=findlist.GetHeadPosition();
		    for(int j=0;j<loop;j++)
			{
			    CStack ts2=findlist.GetAt(pos2);
			    CStack virstack1,virstack2;
			    virstack1=ts1;
			    virstack2=ts2;
				if(ts1.nIndex==ts2.nIndex)
					continue;
			    for(int m=0;m<4;m++)
				{
				    if(virstack1.coil[m].m_strCoilNum=="")
					    continue;
				    else
					{
					    for(int n=0;n<4;n++)
						{
						    if((ts1.sym==false&&ts2.sym==false)||(ts1.sym==true&&ts2.sym==true&&(ts1.coil[n].m_strCoilNum=="00000000"&&ts2.coil[m].m_strCoilNum=="00000000"))||ts2.coil[n].m_strCoilNum=="00000000"||ts2.coil[n].m_strCoilNum=="")
							    continue;
						    COb pob;
					        pob=virstack2.coil[n]; //Exchange the coil
					        virstack2.coil[n]=virstack1.coil[m];
					        virstack1.coil[m]=pob;
					        virstack1.furnace=ts1.furnace;
					        virstack1.Coil_Num=ts1.Coil_Num;
					        virstack2.furnace=ts2.furnace;
					        virstack2.Coil_Num=ts2.Coil_Num;
						    if((!virstack1.sym||CheckMatch(virstack1))&&(!virstack2.sym||CheckMatch(virstack2))&&((!virstack1.sym||virstack1.SumWidth()<4700))&&((!virstack2.sym||virstack2.SumWidth()<4700)))
							{
							    float my=0;
						        if(((ts1.coil[m].m_strCoilNum=="00000000"&&ts1.sym==true)||(ts2.coil[n].m_strCoilNum=="00000000"&&ts2.sym==true))&&(ts1.sym!=ts2.sym&&ts2.coil[n].m_strCoilNum!=ts1.coil[m].m_strCoilNum))
							        my=0;
						
						        float cost=0-ts1.sym*(GetC1(ts1)+GetC2(ts1)+GetOther(ts1))-ts2.sym*(GetC1(ts2)+GetC2(ts2)+GetOther(ts2))
							       +virstack1.sym*(GetC1(virstack1)+GetC2(virstack1)+GetOther(virstack1))+virstack2.sym*(GetC1(virstack2)+GetC2(virstack2)+GetOther(virstack2))-my;
								if(cost<minicost)
								{
									minicost=cost;
									minitack=ts1;
								}
							}//判断交换合理
							pob=virstack2.coil[n];
					        virstack2.coil[n]=virstack1.coil[m];
					        virstack1.coil[m]=pob;
						} //第二个炉子
					} //可以搜索交换
				}//第1个炉子
				findlist.GetNext(pos2);
			}
			findlist.GetNext(pos1);
		}//总循环
		return minitack;
}

MyTS::MyTS(void)
{
}

MyTS::~MyTS(void)
{
}
