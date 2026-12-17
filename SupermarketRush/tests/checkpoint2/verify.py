from pathlib import Path
import subprocess, sys, tempfile
base=Path(__file__).resolve().parent
exe=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else base.parents[1]/'x64/Debug/SupermarketRush.exe'
common='1 0 0 1 2\nE 0 5 2\n20\n1\n1 Milk Food 10 20\n'
cases={
'partial': (common+'2\nC R 0 1 3 1 19 1 4 2 1\nC E 1 2 1 1 1\n',['20 1 0 0 20 20 200 OK','Total rejected units: 5','Unserved customers: 1']),
'break': (common.replace('0 5 2','0 1 2')+'2\nC R 0 1 1 1 2\nC R 0 2 1 1 1\n',['5 2 0 4 1 1 10 OK']),
'priority': (common+'3\nC R 0 1 1 1 1\nC E 0 2 1 1 3\nC E 0 3 1 1 1\n',['1 3 0 0 1 1 10 OK','4 2 0 1 3 3 30 OK','5 1 0 4 1 1 10 OK']),
'undo': (common+'5\nZ 0\nC E 0 1 1 1 2\nM 1 1 50 0\nZ 2\nF 2 1\n',['2 1 0 0 2 2 20 UNDONE','price=50 stock=2','Total revenue: 0','empty history']),
'undo_overflow': (common+'4\nC E 0 1 1 1 2\nM 2 1 10 2147483647\nZ 2\nF 2 1\n',[
    '2 1 0 0 2 2 20 UNDONE',
    '[t=2] UNDO T1 customer 1 discarded 2 of product 1 (stock overflow) OK',
    'price=10 stock=2147483647',
    'Total revenue: 0',
]),
'leave': (common+'5\nC R 0 1 1 1 5\nC R 0 2 1 1 1\nC E 1 3 1 1 1\nL 2 3\nL 2 1\n',['Left customers: 1','6 2 0 5 1 1 10 OK']),
'urgent': (common+'4\nC R 0 1 1 1 4\nC R 0 2 1 1 2\nC R 1 3 1 1 1\nU 2 3\n',['5 3 1 3 1 1 10 OK','7 2 0 5 2 2 20 OK']),
'closed': (common.replace('E 0','E 3').replace('\n20\n','\n2\n')+'1\nC R 0 1 1 1 1\n',['4 1 0 3 1 1 10 OK','(%): 100']),
'missing': (common+'5\nC E 0 1 1 2 1\nC R 0 2 1 1 1\nD 1 1\nZ 1\nF 8 1\n',['1 2 0 0 1 1 10 UNDONE','discarded 1','[t=8] FIND 1 -> not found']),
'switch': ('2 0 0 1 2\nS 0 5 2\nE 3 5 2\n20\n1\n1 Milk Food 10 20\n2\nC R 0 1 1 1 6\nC R 0 2 1 1 1\n0 2\n2 0\n',['SWITCH 2 -> C2 walk 2','6 2 0 5 1 1 10 OK']),
'rush': ('2 1 1 1 2\nE 0 1 2\nS 0 2 3\n3\n2\n1 Milk Food 10 20\n2 Rice Food 20 4\n7\nC R 0 1 1 1 3\nC E 0 2 1 2 3\nC R 1 3 1 1 2\nC R 1 4 1 1 1\nC E 2 5 1 2 3\nC E 2 6 1 1 2\nO 3 S D\n',['Served customers: 6','Total rejected units: 2','Transactions created: 6'])}
walk = cases['switch'][0].replace('0 2\n2 0','0 5\n5 0')
manual = walk.replace('\n2\nC R','\n3\nC R').replace('\n0 5\n','\nU 4 2\n0 5\n')
cases['switch_auto'] = (walk.replace('\n20\n','\n3\n'), ['walk 5','9 2 0 8 1 1 10 OK','(%): 50'])
cases['switch_manual'] = (manual, ['walk 5','9 2 0 8 1 1 10 OK','(%): 0'])
cases['switch_leave'] = (manual.replace('\n3\nC R','\n5\nC R').replace('U 4 2','U 4 2\nL 5 2\nC E 5 3 1 1 1'), ['walk 5','Left customers: 1','6 3 5 0 1 1 10 OK','Served customers: 2'])
for name in ['requirements_sample','all_events','same_timestamp']:
    cases[name]=((base.parent/'data'/(name+'.txt')).read_text(),{'requirements_sample':['Total revenue: 265','Average service time: 13.25','Average waiting time: 0.75'],'all_events':['[t=9] UNDO','SORT S D'],'same_timestamp':['4 1 0 0 4 2 90 OK']}[name])
with tempfile.TemporaryDirectory() as temp:
    for name,(content,expected) in cases.items():
        src=Path(temp)/'case.txt'
        src.write_text(content)
        out=Path(temp)/'report.txt'
        for mode in ['silent','console']:
            result=subprocess.run([exe,src,mode+('+switch' if name.startswith('switch') else ''),out],input='\n'*100,text=True,capture_output=True,timeout=5)
            assert result.returncode==0,(name,result.stderr)
            report=out.read_text()
            for fragment in expected: assert fragment in report,(name,fragment,report)
            if mode=='silent': reference=report
            else: assert reference==report and 'COMPLETE' in result.stdout,name
        print(name,'passed')
        if '--save' not in sys.argv:
            assert (base/(name+'.txt')).read_text()==content, name
            assert (base/(name+'.out')).read_text()==reference, name
        if '--save' in sys.argv:
            (base/(name+'.txt')).write_text(content)
            (base/(name+'.out')).write_text(reference)

