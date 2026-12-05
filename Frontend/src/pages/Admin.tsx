import { useEffect, useState } from "react";
import { Link, Navigate, useNavigate } from "react-router-dom";
import { ArrowUpRight, Package, ClipboardCheck, Activity, ShieldCheck, Plus, Search, Pencil, Trash2, Check, X, Undo2, RefreshCw, Eye } from "lucide-react";
import { api, getToken } from "../services/api";
import type { Activity as ActivityType, Claim, DashboardData, Item } from "../types";
import { Empty, ErrorState, Loading, Notice } from "../components/UI";

export function Login() {
  const [username, setUsername] = useState(""); const [password, setPassword] = useState("");
  const [busy, setBusy] = useState(false); const [error, setError] = useState(""); const navigate = useNavigate();
  if (getToken()) return <Navigate to="/admin/dashboard" replace/>;
  const submit = async (e: React.FormEvent) => { e.preventDefault(); setBusy(true); setError(""); try { await api.login({ username, password }); if (!getToken()) throw new Error("Login response did not contain a recognized session token. Check the backend login response contract."); navigate("/admin/dashboard"); } catch (e) { setError(e instanceof Error ? e.message : "Login failed."); } finally { setBusy(false); } };
  return <main className="login-page"><div className="login-glow"/><div className="login-card"><Link to="/" className="brand"><span className="brand-mark"><ShieldCheck size={19}/></span><span>Campus<span className="brand-accent">Find</span><small>ADMIN ACCESS</small></span></Link><span className="eyebrow">RESTRICTED WORKSPACE</span><h1>Welcome <em>back.</em></h1><p>Sign in to manage campus lost and found records.</p><form onSubmit={submit}><label>Username<input value={username} onChange={e => setUsername(e.target.value)} autoComplete="username" required placeholder="Admin username"/></label><label>Password<input type="password" value={password} onChange={e => setPassword(e.target.value)} autoComplete="current-password" required placeholder="Your password"/></label>{error && <div className="inline-error">{error}</div>}<button className="btn btn-primary btn-full" disabled={busy}>{busy ? "Signing in..." : "Sign in securely"} <ArrowUpRight size={17}/></button></form><div className="login-foot"><ShieldCheck size={15}/> Authorized administrators only</div></div></main>;
}

function useLoad<T>(loader: () => Promise<T>, deps: unknown[] = []) {
  const [data, setData] = useState<T | null>(null); const [loading, setLoading] = useState(true); const [error, setError] = useState("");
  const reload = async () => { setLoading(true); setError(""); try { setData(await loader()); } catch (e) { setError(e instanceof Error ? e.message : "Request failed"); } finally { setLoading(false); } };
  useEffect(() => { void reload(); // eslint-disable-next-line react-hooks/exhaustive-deps
  }, deps);
  return { data, loading, error, reload, setData };
}
function PageTitle({ eyebrow, title, detail, action }: { eyebrow: string; title: string; detail: string; action?: React.ReactNode }) {
  return <div className="admin-page-title"><div><span className="eyebrow">{eyebrow}</span><h1>{title}</h1><p>{detail}</p></div>{action}</div>;
}
function Metric({ label, value, icon: Icon, note }: { label: string; value: string; icon: any; note: string }) {
  return <div className="metric-card"><div className="metric-top"><span>{label}</span><span className="metric-icon"><Icon size={19}/></span></div><strong>{value}</strong><small>{note}</small></div>;
}
export function Dashboard() {
  const { data, loading, error, reload } = useLoad<DashboardData>(() => api.dashboard());
  const { data: activities } = useLoad<ActivityType[]>(() => api.activities());
 const summary = (data?.statistics ?? data) as Record<string, unknown> | undefined;
const entries = summary ? Object.entries(summary).filter(([, v]) => typeof v === "number" || typeof v === "string") : [];
  return <><PageTitle eyebrow="OVERVIEW" title="Dashboard" detail="A live overview of your campus lost and found workspace." action={<button className="btn btn-outline btn-small" onClick={reload}><RefreshCw size={15}/> Refresh</button>}/>
    {loading ? <Loading label="Loading dashboard data..."/> : error ? <ErrorState message={error} retry={reload}/> : data && entries.length ? <div className="metrics-grid">{entries.slice(0,4).map(([k,v]) => <Metric key={k} label={k.replace(/([A-Z])/g," $1").replace(/[_-]/g," ")} value={String(v)} icon={Package} note="Reported by backend"/> )}</div> : <Empty title="Dashboard data unavailable" detail="The backend has not returned dashboard summary values. No statistics are fabricated."/>}
    <div className="content-panel"><div className="panel-heading"><div><span className="eyebrow">LATEST UPDATES</span><h2>Recent activity</h2></div><Link to="/admin/activities" className="text-link">View history <ArrowUpRight size={15}/></Link></div>{activities?.length ? activities.slice(0,5).map((a,i)=><div className="activity-row" key={a.id ?? i}><span className="activity-dot"/><div><strong>{a.action || a.description || "Activity"}</strong><small>{a.timestamp || a.date || "Timestamp not provided"}</small></div></div>) : <Empty title="No activity to show" detail="Real activity records will appear here when returned by the backend."/>}</div></>;
}

export function ItemsAdmin() {
  const { data, loading, error, reload } = useLoad<Item[]>(() => api.adminItems());
  const [query,setQuery]=useState(""); const [formOpen,setFormOpen]=useState(false); const [edit,setEdit]=useState<Item|null>(null);const [viewItem,setViewItem]=useState<Item|null>(null); const [notice,setNotice]=useState(""); const [fail,setFail]=useState("");
 
const [form, setForm] = useState({
  id: "",
  name: "",
  category: "",
  description: "",
  location: "",
  status: "Found",
  reporterType: "Student",
  reportedBy: "",
  reporterId: "",
  reporterDepartment: ""
});

 
const openAdd = () => {
  setEdit(null);
  setForm({
    id: "",
    name: "",
    category: "",
    description: "",
    location: "",
    status: "Found",
    reporterType: "Student",
    reportedBy: "",
    reporterId: "",
    reporterDepartment: ""
  });
  setFormOpen(true);
};

const openEdit = (item: Item) => {
  setEdit(item);
  setForm({
    id: String(item.id),
    name: item.name,
    category: item.category,
    description: item.description,
    location: item.location,
    status: item.status,
    reporterType: item.reporterType || "Student",
    reportedBy: item.reportedBy || "",
    reporterId: item.reporterId || "",
    reporterDepartment: item.reporterDepartment || ""
  });
  setFormOpen(true);
};

  
const save = async (e: React.FormEvent) => {
  e.preventDefault();
  setNotice("");
  setFail("");

  const body = {
    id: Number(form.id),
    name: form.name,
    category: form.category,
    description: form.description,
    location: form.location,
    status: form.status,
    reporterType: form.reporterType,
    reportedBy: form.reportedBy,
    reporterId: form.reporterId,
    reporterDepartment: form.reporterDepartment
  };

  try {
    if (edit) {
      await api.updateItem(edit.id, body);
    } else {
      await api.createItem(body);
    }

    setNotice("Item saved successfully!");
    setFormOpen(false);
    await reload();
  } catch (e) {
    setFail(e instanceof Error ? e.message : "Save failed");
  }
};

  const remove=async(item:Item)=>{if(!window.confirm(`Delete item ${item.id} — ${item.name}?`))return;setNotice("");setFail("");try{await api.deleteItem(item.id);setNotice("Server confirmed deletion.");await reload();}catch(e){setFail(e instanceof Error?e.message:"Delete failed");}};
  const rows=(data||[]).filter(i=>`${i.id} ${i.name} ${i.category} ${i.location}`.toLowerCase().includes(query.toLowerCase()));
  return <><PageTitle eyebrow="RECORD MANAGEMENT" title="Manage items" detail="Create, update and maintain lost and found item records." action={<button className="btn btn-primary btn-small" onClick={openAdd}><Plus size={16}/> Add item</button>}/>{notice&&<Notice>{notice}</Notice>}{fail&&<Notice kind="error">{fail}</Notice>}<div className="content-panel"><div className="table-toolbar"><label className="search-box"><Search size={17}/><input value={query} onChange={e=>setQuery(e.target.value)} placeholder="Search items..."/></label><button className="btn btn-outline btn-small" onClick={reload}><RefreshCw size={15}/> Refresh</button></div>{loading?<Loading/>:error?<ErrorState message={error} retry={reload}/>:rows.length===0?<Empty title={data?.length?"No matching items":"No item records yet"} detail="Only real records from your C++ backend are displayed here."/>:<div className="table-scroll"><table><thead><tr><th>Item</th><th>Category</th><th>Location</th><th>Status</th><th>Actions</th></tr></thead><tbody>{rows.map(i=><tr key={i.id}><td><strong>{i.name}</strong><small>#{i.id}</small></td><td>{i.category}</td><td>{i.location}</td><td><span className="status-pill">{i.status}</span></td><td><div className="row-actions">
  <button title="View Details" onClick={()=>setViewItem(i)}><Eye size={16}/></button>
  <button title="Edit" onClick={()=>openEdit(i)}><Pencil size={16}/></button>
  <button title="Delete" onClick={()=>remove(i)}><Trash2 size={16}/></button>
</div></td></tr>)}</tbody></table></div>}</div>
  {viewItem && (
  <div className="modal-backdrop">
    <div className="modal">
      <div className="modal-head">
        <div>
          <span className="eyebrow">ITEM DETAILS</span>
          <h2>{viewItem.name}</h2>
        </div>
        <button className="icon-btn" onClick={() => setViewItem(null)}>
          <X />
        </button>
      </div>

      <div className="form-row">
        <p><strong>Item ID:</strong> {viewItem.id}</p>
        <p><strong>Category:</strong> {viewItem.category}</p>
        <p><strong>Description:</strong> {viewItem.description}</p>
        <p><strong>Location:</strong> {viewItem.location}</p>
        <p><strong>Status:</strong> {viewItem.status}</p>
        <p><strong>Reporter Type:</strong> {viewItem.reporterType || "—"}</p>
        <p><strong>Reported By:</strong> {viewItem.reportedBy || "—"}</p>
        <p><strong>Reporter ID:</strong> {viewItem.reporterId || "—"}</p>
        <p><strong>Department:</strong> {viewItem.reporterDepartment || "—"}</p>
      </div>

      <div className="modal-actions">
        <button className="btn btn-primary" onClick={() => setViewItem(null)}>
          Close
        </button>
      </div>
    </div>
  </div>
)}{formOpen&&<div className="modal-backdrop"><div className="modal"><div className="modal-head"><div><span className="eyebrow">{edit?"UPDATE RECORD":"NEW RECORD"}</span><h2>{edit?"Edit item":"Add an item"}</h2></div><button className="icon-btn" onClick={()=>setFormOpen(false)}><X/></button></div><form onSubmit={save}><div className="form-row"><label>Item ID<input value={form.id} onChange={e=>setForm({...form,id:e.target.value})} required disabled={!!edit}/></label><label>Status<select value={form.status} onChange={e=>setForm({...form,status:e.target.value})}><option>Found</option><option>Lost</option></select></label></div><label>Item name<input value={form.name} onChange={e=>setForm({...form,name:e.target.value})} required/></label><div className="form-row"><label>Category<input value={form.category} onChange={e=>setForm({...form,category:e.target.value})} required/></label><label>Location<input value={form.location} onChange={e=>setForm({...form,location:e.target.value})} required/></label></div><label>Description<textarea rows={3} value={form.description} onChange={e=>setForm({...form,description:e.target.value})} required/></label>
<div className="form-row">
  <label>
    Reporter Type
    <select
      value={form.reporterType}
      onChange={e => setForm({...form, reporterType: e.target.value})}
      required
    >
      <option value="Student">Student</option>
      <option value="Staff">Staff</option>
    </select>
  </label>

  <label>
    Reported By
    <input
      value={form.reportedBy}
      onChange={e => setForm({...form, reportedBy: e.target.value})}
      placeholder="Enter reporter name"
      required
    />
  </label>
</div>

<div className="form-row">
  <label>
    Reporter ID
    <input
      value={form.reporterId}
      onChange={e => setForm({...form, reporterId: e.target.value})}
      placeholder="Enter student/staff ID"
      required
    />
  </label>

  <label>
    Reporter Department
    <input
      value={form.reporterDepartment}
      onChange={e => setForm({...form, reporterDepartment: e.target.value})}
      placeholder="Enter department"
      required
    />
  </label>
</div>
<div className="modal-actions"><button type="button" className="btn btn-outline" onClick={()=>setFormOpen(false)}>Cancel</button><button className="btn btn-primary">Save item</button></div><p className="form-hint">The item is saved only if the backend confirms the request. Confirm field names with the C++ API before final testing.</p></form></div></div>}</>;
}

export function ClaimsAdmin() {
  const {data,loading,error,reload}=useLoad<Claim[]>(()=>api.claims()); const [busy,setBusy]=useState<string|number|null>(null); const [notice,setNotice]=useState(""); const [fail,setFail]=useState("");
  const act=async(id:string|number,approve:boolean)=>{setBusy(id);setNotice("");setFail("");try{if(approve)await api.approveClaim(id);else await api.rejectClaim(id);setNotice("Server confirmed the claim decision.");await reload();}catch(e){setFail(e instanceof Error?e.message:"Claim action failed");}finally{setBusy(null);}};
  return <><PageTitle eyebrow="CLAIM REVIEW" title="Manage claims" detail="Review submissions and record an administrative decision." action={<button className="btn btn-outline btn-small" onClick={reload}><RefreshCw size={15}/> Refresh</button>}/>{notice&&<Notice>{notice}</Notice>}{fail&&<Notice kind="error">{fail}</Notice>}<div className="content-panel">{loading?<Loading/>:error?<ErrorState message={error} retry={reload}/>:!data?.length?<Empty title="No claims submitted" detail="Submitted claims from the public website will appear here when returned by the backend." icon={<ClipboardCheck/>}/>:<div className="table-scroll"><table><thead><tr><th>Claim</th><th>Item ID</th><th>Claimant</th><th>Details</th><th>Status</th><th>Review</th></tr></thead><tbody>{data.map(c=><tr key={c.id}><td><strong>#{c.id}</strong><small>{c.createdAt||"Date not provided"}</small></td><td>{c.itemId}</td><td>{c.claimantName||"Not provided"}<small>{c.contactInformation||""}</small></td><td>{c.claimDescription||"—"}</td><td><span className="status-pill">{c.status||"Pending"}</span></td><td><div className="row-actions"><button title="Approve" disabled={busy===c.id} onClick={()=>act(c.id,true)}><Check size={16}/></button><button title="Reject" disabled={busy===c.id} onClick={()=>act(c.id,false)}><X size={16}/></button></div></td></tr>)}</tbody></table></div>}</div></>;
}

export function ActivitiesAdmin() {
  const {data,loading,error,reload}=useLoad<ActivityType[]>(()=>api.activities());
  return <><PageTitle eyebrow="AUDIT TRAIL" title="Activity history" detail="Review actions recorded by the backend." action={<button className="btn btn-outline btn-small" onClick={reload}><RefreshCw size={15}/> Refresh</button>}/><div className="content-panel">{loading?<Loading/>:error?<ErrorState message={error} retry={reload}/>:!data?.length?<Empty title="No activity recorded" detail="The activity timeline will populate only with genuine backend events." icon={<Activity/>}/>:data.map((a,i)=><div className="activity-row" key={a.id??i}><span className="activity-dot"/><div><strong>{a.action||a.description||"Activity"}</strong><small>{a.timestamp||a.date||"Timestamp not provided"}</small></div></div>)}</div></>;
}

export function UndoAdmin() {
  const [busy,setBusy]=useState(false);const [message,setMessage]=useState("");const [error,setError]=useState("");
  const run=async()=>{if(!window.confirm("Request the backend to undo its last supported action?"))return;setBusy(true);setMessage("");setError("");try{const result=await api.undo();setMessage(typeof result==="string"?result:"The backend accepted the undo request.");}catch(e){setError(e instanceof Error?e.message:"Undo request failed");}finally{setBusy(false);}};
  return <><PageTitle eyebrow="RECOVERY TOOLS" title="Undo history" detail="Request reversal of the last action supported by the backend."/><div className="content-panel undo-panel"><div className="undo-icon"><Undo2 size={28}/></div><h2>Undo last supported action</h2><p>This sends a request to the C++ backend. The operation may not be reversible, so review carefully before proceeding.</p>{message&&<Notice>{message}</Notice>}{error&&<Notice kind="error">{error}</Notice>}<button className="btn btn-primary" onClick={run} disabled={busy}>{busy?"Processing...":"Undo last action"} <Undo2 size={16}/></button></div></>;
}
