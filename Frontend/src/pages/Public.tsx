import { useEffect, useMemo, useState } from "react";
import { Link } from "react-router-dom";
import { ArrowRight, Search, ShieldCheck, MapPin, Clock3, PackageCheck, HandHeart, BellRing, Filter, X } from "lucide-react";
import { api } from "../services/api";
import type { Item } from "../types";
import { Empty, ErrorState, Loading } from "../components/UI";

export function Home() {
  return <main><section className="hero"><div className="hero-shade"/><div className="hero-content"><div className="hero-kicker"><span/> A SMARTER CAMPUS COMMUNITY</div><h1>Lost something<br/>on <em>campus?</em></h1><p>Good things find their way back. Discover found belongings and reconnect with what matters.</p><div className="hero-actions"><Link to="/found-items" className="btn btn-primary">Explore found items <ArrowRight size={17}/></Link><a href="#how-it-works" className="btn btn-glass">How it works</a></div><div className="hero-foot"><span><ShieldCheck size={15}/> Simple & secure</span><span><PackageCheck size={15}/> Community powered</span></div></div><div className="hero-scroll">SCROLL TO EXPLORE <span/></div></section>
    <section className="section process-section" id="how-it-works"><div className="section-heading"><span className="eyebrow">A SIMPLE WAY BACK</span><h2>One small step closer<br/>to <em>found.</em></h2><p>Our process makes it easier to discover found belongings and submit a claim.</p></div><div className="process-grid"><article className="process-card"><div className="process-icon"><Search/></div><span className="step">01 / DISCOVER</span><h3>Explore found items</h3><p>Browse the public listing and look for something that belongs to you.</p></article><article className="process-card"><div className="process-icon"><HandHeart/></div><span className="step">02 / SUBMIT</span><h3>Send a claim</h3><p>Share the details needed to help the administrator verify your claim.</p></article><article className="process-card"><div className="process-icon"><BellRing/></div><span className="step">03 / RECONNECT</span><h3>Await verification</h3><p>An administrator reviews submitted claims and updates their status.</p></article></div></section>
    <section className="feature-band"><div className="feature-image"/><div className="feature-copy"><span className="eyebrow">MADE FOR CAMPUS LIFE</span><h2>Less searching.<br/><em>More finding.</em></h2><p>A central place to help campus belongings find their way back to the people who miss them.</p><Link to="/found-items" className="text-link">Browse found items <ArrowRight size={17}/></Link></div></section>
    <section className="section about-strip"><div><span className="eyebrow">CAMPUS LOST & FOUND</span><h2>Small things matter.<br/><em>Let's bring them back.</em></h2></div><p>A focused item-tracking platform that brings public discovery and responsible administrative review into one place.</p></section>
  </main>;
}

export function FoundItems() {
  const [items, setItems] = useState<Item[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState("");
  const [search, setSearch] = useState("");
  const [category, setCategory] = useState("All categories");
  const load = async () => { setLoading(true); setError(""); try { setItems(await api.publicFoundItems()); } catch (e) { setError(e instanceof Error ? e.message : "Network error"); } finally { setLoading(false); } };
  useEffect(() => { void load(); }, []);
  const categories = useMemo(() => ["All categories", ...Array.from(new Set(items.map(i => i.category).filter(Boolean)))], [items]);
  const filtered = items.filter(i => `${i.name} ${i.description} ${i.location} ${i.category}`.toLowerCase().includes(search.toLowerCase()) && (category === "All categories" || i.category === category));
  return <main className="page-wrap"><section className="page-hero compact"><span className="eyebrow">THE FOUND COLLECTION</span><h1>Discover what’s <em>found.</em></h1><p>Browse belongings reported as found around campus.</p></section><section className="items-area"><div className="filter-bar"><label className="search-box"><Search size={18}/><input value={search} onChange={e => setSearch(e.target.value)} placeholder="Search items, places or categories..."/></label><label className="select-box"><Filter size={16}/><select value={category} onChange={e => setCategory(e.target.value)}>{categories.map(c => <option key={c}>{c}</option>)}</select></label><span className="result-count">{loading ? "Loading…" : `${filtered.length} results`}</span></div>
    {loading ? <Loading label="Finding campus records..."/> : error ? <ErrorState message={error} retry={load}/> : filtered.length === 0 ? <Empty title={items.length ? "No matching items" : "No found items yet"} detail={items.length ? "Try changing your search or category filter." : "There are currently no public found-item records. New records will appear here when the campus team adds them."} icon={<PackageCheck size={25}/>} /> : <div className="items-grid">{filtered.map(item => <article className="item-card" key={item.id}><div className="item-visual"><div className="item-symbol"><PackageCheck size={30}/></div><span className="status-pill">{item.status}</span></div><div className="item-body"><span className="item-category">{item.category || "Uncategorized"}</span><h3>{item.name}</h3><p>{item.description}</p><div className="item-meta"><span><MapPin size={14}/>{item.location}</span><span><span className="hash">#</span>{item.id}</span></div><Link className="btn btn-outline btn-full" to={`/claim/${encodeURIComponent(String(item.id))}`}>Submit a claim <ArrowRight size={15}/></Link></div></article>)}</div>}</section></main>;
}

export function ClaimPage() {
  const [itemId, setItemId] = useState("");
  const [name, setName] = useState("");
  const [contact, setContact] = useState("");
  const [details, setDetails] = useState("");
  const [claimantType, setClaimantType] = useState("Student");
const [claimantId, setClaimantId] = useState("");
const [claimantDepartment, setClaimantDepartment] = useState("");
  const [busy, setBusy] = useState(false);
  const [message, setMessage] = useState("");
  const [error, setError] = useState("");
  useEffect(() => { const id = window.location.pathname.split("/").pop(); setItemId(decodeURIComponent(id || "")); }, []);
  const submit = async (e: React.FormEvent) => {
    e.preventDefault(); setError(""); setMessage("");
    if (!itemId || !name.trim() || !contact.trim() || !details.trim()) { setError("Please complete all fields."); return; }
    setBusy(true);
    try {
      // Confirm these field names with the existing C++ ClaimManager before relying on submission.
      await api.submitClaim({
  itemId: Number(itemId) || itemId,
  claimantType,
  claimantName: name.trim(),
  claimantId: claimantId.trim(),
  claimantDepartment: claimantDepartment.trim(),
  contactInformation: contact.trim(),
  claimDescription: details.trim()
});
      setMessage("Your claim was submitted. The server accepted the request.");
      setName(""); setContact(""); setDetails("");
    } catch (e) { setError(e instanceof Error ? e.message : "Could not submit claim."); }
    finally { setBusy(false); }
  };
  return <main className="page-wrap"><section className="page-hero compact"><span className="eyebrow">CLAIM A BELONGING</span><h1>Tell us why it’s <em>yours.</em></h1><p>Provide details that can help the campus administrator verify your claim.</p></section><section className="form-card claim-card"><form onSubmit={submit}><div className="form-row"><label>Item ID<input value={itemId} onChange={e => setItemId(e.target.value)} required/></label><label>Your name<input value={name} onChange={e => setName(e.target.value)} placeholder="Enter your name" required/></label><label>
  Claimant Type
  <select value={claimantType} onChange={e => setClaimantType(e.target.value)} required>
    <option value="Student">Student</option>
    <option value="Staff">Staff</option>
  </select>
</label>

<label>
  Student / Staff ID
  <input
    value={claimantId}
    onChange={e => setClaimantId(e.target.value)}
    placeholder="Enter your ID"
    required
  />
</label>

<label>
  Department
  <input
    value={claimantDepartment}
    onChange={e => setClaimantDepartment(e.target.value)}
    placeholder="Enter your department"
    required
  />
</label></div><label>Contact information<input value={contact} onChange={e => setContact(e.target.value)} placeholder="Email or phone number" required/></label><label>Describe the item and why you believe it belongs to you<textarea value={details} onChange={e => setDetails(e.target.value)} rows={5} placeholder="Include identifying details that only the owner would know..." required/></label>{error && <div className="inline-error">{error}</div>}{message && <div className="inline-success">{message}</div>}<button className="btn btn-primary btn-full" disabled={busy}>{busy ? "Submitting..." : "Submit claim"} <ArrowRight size={16}/></button><p className="form-hint">Your claim details are sent to the campus server for review.</p></form></section></main>;
}
