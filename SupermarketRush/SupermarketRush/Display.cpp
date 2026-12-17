#define NOMINMAX
#include <windows.h>
#include "Engine.h"
using namespace std;

static string label(Customer* c)
{
    string type = c->getType() == CustomerType::Express ? "E" : "R";
    return type + to_string(c->getId()) + "(" + to_string(c->getTotalRequestedItems()) + ") ";
}

string Engine::transactionPanelText() const
{
    ostringstream out;
    out << "HISTORY    Latest first\n";
    const Node<Transaction*>* current = history.getTop();

    while (current != nullptr) {
        const Transaction* transaction = current->getItem();
        out << "T" << transaction->getNumber()
            << "    Customer " << transaction->getCustomerID()
            << "    Counter " << transaction->getCounterNumber()
            << "    Finished " << transaction->getFinishTime()
            << "    Bill " << transaction->getBillTotal() << '\n';
        current = current->getNext();
    }

    return out.str();
}

string Engine::statisticsPanelText() const
{
    ostringstream out;
    out << "STATISTICS\n";
    out << "Customers " << stats.getTotalCustomers()
        << "    Express " << stats.getExpressCustomers()
        << "    Regular " << stats.getRegularCustomers() << '\n';
    out << "Counters " << stats.getTotalCounters()
        << "    Express " << stats.getExpressCounters()
        << "    Standard " << stats.getStandardCounters() << '\n';
    out << "Served " << stats.getServedCount()
        << "    Unserved " << stats.getUnservedCount()
        << "    Left " << stats.getLeftCount() << '\n';
    out << "Average wait " << stats.getAverageWait()
        << "    Average service " << stats.getAverageService() << '\n';
    out << "Auto-escalated " << stats.getAutoEscalatedPercent() << "%\n";
    out << "Transactions " << stats.getTransactionCount()
        << "    Undone " << stats.getUndoneTransactionCount()
        << "    Revenue " << stats.getRevenue() << '\n';
    out << "Rejected units " << stats.getRejectedUnits() << '\n';
    return out.str();
}

string Engine::snapshot() const
{
    ostringstream out;
    int waiting = express.getSize() + beforeOpening.getSize(), busy = 0;
    for (int i = 0; i < n; ++i) {
        Counter* c = sim.getCounter(i);
        waiting += c->getRegularQueue().getSize() + reserved(i);
        if (c->getState() == CounterState::Busy) ++busy;
    }
    out << (sim.getCurrentTime() ? "Tick " + to_string(sim.getCurrentTime()-1) : "Ready")
        << "     Waiting " << waiting << "     In service " << busy << "     Done " << done.getCount()
        << "     Revenue " << history.getRevenue() << "     Transactions " << history.getSize()
        << (isFinished() ? "     COMPLETE" : "") << '\n';
    out << "CHECKOUT    R = Regular    E = Express    ( ) = units    Green free / Blue busy / Amber break / Grey closed\n";
    for (int i = 0; i < n; ++i) {
        Counter* c = sim.getCounter(i);
        out << "C" << i+1 << (c->getType()==CounterType::Express ? " Express    " : " Standard   ");
        if (reserved(i)) out << "Walking " << label(walking[i]) << "until " << arrival[i];
        else if (c->isAvailable()) out << "Free";
        else if (c->getState()==CounterState::Closed) out << "Closed until " << c->getOpenTime();
        else if (c->getState()==CounterState::OnBreak) out << "Break until " << c->getBreakEndTime();
        else out << "Busy " << label(c->getCurrentCustomer()) << "until " << c->getFinishTime();
        out << "     Queue  ";
        for (auto p = c->getRegularQueue().getHead(); p; p=p->next) out << label(p->value);
        out << '\n';
    }
    PriorityQueue<Customer*> view;
    express.copyPointersTo(view);
    out << "Express queue    ";
    while (!view.isEmpty()) out << label(view.dequeue());
    out << "\nBefore opening   ";
    for (auto p=beforeOpening.getHead(); p; p=p->next) out << label(p->value);
    out << "\nINVENTORY    Low stock at 5 units or fewer\n";
    for (auto p=data.getCatalogue().getHead(); p; p=p->next) {
        Product* item=p->value;
        int stock=item->getStock();
        out << (stock==0 ? "ZERO " : stock<=5 ? "LOW  " : "     ")
            << item->getId() << "   " << item->getName() << "    Stock " << stock
            << "    Price " << item->getUnitPrice() << '\n';
    }
    out << transactionPanelText();
    out << statisticsPanelText();
    return out.str();
}

class Window
{
    Engine& engine;
    int delay = 500, scroll = 0, limit = 0;
    bool playing = false;
    HFONT font = nullptr;

    void paint(HWND hwnd)
    {
        PAINTSTRUCT ps;
        HDC dc=BeginPaint(hwnd,&ps);
        RECT area;
        GetClientRect(hwnd,&area);
        SelectObject(dc,font);
        SetBkMode(dc,TRANSPARENT);
        int y=65-scroll;
        istringstream lines(engine.snapshot());
        string line;
        while (getline(lines,line)) {
            COLORREF bg=RGB(242,246,250), ink=RGB(25,44,65);
            if (line.starts_with("CHECKOUT") || line.starts_with("INVENTORY") || line.starts_with("HISTORY") || line.starts_with("STATISTICS")) 
            {
                bg=RGB(27,54,81);
                ink=RGB(255,255,255);
            } else if (line.starts_with("C")) {
                if (line.find("Busy")!=string::npos) bg=RGB(191,220,255);
                else if (line.find("Free")!=string::npos) bg=RGB(183,240,217);
                else if (line.find("Closed")!=string::npos) bg=RGB(218,222,229);
                else bg=RGB(255,225,161);
            } else if (line.starts_with("ZERO")) bg=RGB(255,191,190);
            else if (line.starts_with("LOW")) bg=RGB(255,230,177);
            RECT text={28,y+7,area.right-28,y+7};
            UINT flags=DT_WORDBREAK|DT_NOPREFIX;
            DrawTextA(dc,line.c_str(),-1,&text,flags|DT_CALCRECT);
            RECT box={14,y,area.right-14,text.bottom+7};
            HBRUSH brush=CreateSolidBrush(bg);
            FillRect(dc,&box,brush);
            DeleteObject(brush);
            SetTextColor(dc,ink);
            DrawTextA(dc,line.c_str(),-1,&text,flags);
            y=box.bottom+4;
        }
        limit=max(0,y+scroll-int(area.bottom));
        RECT bar={0,0,area.right,60};
        FillRect(dc,&bar,GetSysColorBrush(COLOR_WINDOW));
        string speed=to_string(delay)+" ms / tick     Scroll with mouse wheel";
        TextOutA(dc,445,21,speed.c_str(),int(speed.size()));
        EndPaint(hwnd,&ps);
    }

    void play(HWND h,bool on)
    {
        playing=on && !engine.isFinished();
        KillTimer(h,1);
        if (playing) SetTimer(h,1,delay,nullptr);
        SetWindowTextA(GetDlgItem(h,2),playing?"Pause":"Play");
    }

    static LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM w,LPARAM l)
    {
        Window* self=reinterpret_cast<Window*>(GetWindowLongPtr(h,GWLP_USERDATA));
        if (msg==WM_NCCREATE) {
            self=static_cast<Window*>(reinterpret_cast<CREATESTRUCT*>(l)->lpCreateParams);
            SetWindowLongPtr(h,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(self));
        }
        if (!self) return DefWindowProcA(h,msg,w,l);
        switch (msg) {
        case WM_PAINT: self->paint(h); return 0;
        case WM_MOUSEWHEEL:
            self->scroll=max(0,min(self->limit,self->scroll-GET_WHEEL_DELTA_WPARAM(w)/2));
            break;
        case WM_COMMAND:
            switch (LOWORD(w)) {
            case 1: self->play(h,false); self->engine.step(); break;
            case 2: self->play(h,!self->playing); break;
            case 3: self->delay=min(4000,self->delay*2); self->play(h,self->playing); break;
            case 4: self->delay=max(50,self->delay/2); self->play(h,self->playing); break;
            }
            break;
        case WM_TIMER:
            if (self->playing) self->engine.step();
            if (self->engine.isFinished()) self->play(h,false);
            break;
        case WM_DESTROY: PostQuitMessage(0); return 0;
        default: return DefWindowProcA(h,msg,w,l);
        }
        InvalidateRect(h,nullptr,TRUE);
        return 0;
    }
public:
    explicit Window(Engine& e):engine(e){}
    void open()
    {
        WNDCLASSA wc{};
        wc.lpfnWndProc=proc;
        wc.hInstance=GetModuleHandle(nullptr);
        wc.lpszClassName="RushDashboard";
        wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
        wc.hbrBackground=GetSysColorBrush(COLOR_WINDOW);
        RegisterClassA(&wc);
        HWND h=CreateWindowA(wc.lpszClassName,"Supermarket Rush",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
            CW_USEDEFAULT,CW_USEDEFAULT,1050,730,nullptr,nullptr,wc.hInstance,this);
        if (!h) { cerr<<"Cannot open dashboard\n"; return; }
        font=CreateFontA(-17,0,0,0,500,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
        const char* names[]={"Step","Play","Slower","Faster"};
        for (int i=0;i<4;++i) {
            HWND b=CreateWindowA("BUTTON",names[i],WS_CHILD|WS_VISIBLE,14+i*105,12,96,35,
                h,reinterpret_cast<HMENU>(INT_PTR(i+1)),wc.hInstance,nullptr);
            SendMessage(b,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);
        }
        ShowWindow(h,SW_SHOW);
        MSG m{};
        while (GetMessageA(&m,nullptr,0,0)>0) {
            TranslateMessage(&m);
            DispatchMessageA(&m);
        }
        DeleteObject(font);
    }
};

void Engine::showWindow()
{
    Window view(*this);
    view.open();
}

