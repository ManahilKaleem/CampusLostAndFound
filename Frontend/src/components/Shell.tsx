import { useState } from "react";
import { Link, NavLink, Outlet, useNavigate } from "react-router-dom";
import { Menu, X, Search, ShieldCheck, Sparkles, LogOut, LayoutDashboard, Package, ClipboardList, History, Undo2 } from "lucide-react";
import { api, clearToken } from "../services/api";

export function PublicShell() {
  const [open, setOpen] = useState(false);
  return <><header className="site-header"><Link className="brand" to="/"><span className="brand-mark"><Search size={19}/></span><span>Campus<span className="brand-accent">Find</span><small>LOST & FOUND</small></span></Link>
    <button className="mobile-toggle" onClick={() => setOpen(!open)} aria-label="Toggle navigation">{open ? <X/> : <Menu/>}</button>
    <nav className={open ? "public-nav open" : "public-nav"}><NavLink to="/" onClick={() => setOpen(false)}>Home</NavLink><NavLink to="/found-items" onClick={() => setOpen(false)}>Found Items</NavLink><a href="/#how-it-works" onClick={() => setOpen(false)}>How it works</a><a href="/#about" onClick={() => setOpen(false)}>About</a><Link className="nav-admin" to="/admin/login" onClick={() => setOpen(false)}><ShieldCheck size={16}/> Admin</Link></nav>
  </header><Outlet/><footer className="footer" id="about"><div className="footer-inner"><div className="brand"><span className="brand-mark"><Search size={19}/></span><span>Campus<span className="brand-accent">Find</span><small>LOST & FOUND</small></span></div><p>A smarter way to reconnect campus belongings with their owners.</p><span className="footer-note">Campus Lost & Found · Item Tracking System</span></div></footer></>;
}

const nav = [
  { to: "/admin/dashboard", label: "Overview", icon: LayoutDashboard },
  { to: "/admin/items", label: "Manage items", icon: Package },
  { to: "/admin/claims", label: "Manage claims", icon: ClipboardList },
  { to: "/admin/activities", label: "Activity history", icon: History },
  { to: "/admin/undo", label: "Undo history", icon: Undo2 }
];

export function AdminShell() {
  const [open, setOpen] = useState(false);
  const navigate = useNavigate();
  const logout = async () => { try { await api.logout(); } catch { clearToken(); } navigate("/admin/login"); };
  return <div className="admin-shell"><aside className={open ? "sidebar open" : "sidebar"}><Link to="/" className="brand sidebar-brand"><span className="brand-mark"><Search size={19}/></span><span>Campus<span className="brand-accent">Find</span><small>ADMIN CONSOLE</small></span></Link><div className="side-label">WORKSPACE</div><nav>{nav.map(n => <NavLink key={n.to} to={n.to} onClick={() => setOpen(false)}><n.icon size={18}/>{n.label}</NavLink>)}</nav><div className="sidebar-bottom"><div className="secure-note"><ShieldCheck size={17}/><span>Protected admin area</span></div><button className="side-logout" onClick={logout}><LogOut size={17}/> Sign out</button></div></aside><main className="admin-main"><header className="admin-topbar"><button className="mobile-toggle" onClick={() => setOpen(!open)}><Menu/></button><div><span className="eyebrow">CAMPUS LOST & FOUND</span><strong>Administration</strong></div><div className="admin-top-right"><span className="live-dot"/> Admin workspace <span className="avatar">A</span></div></header><div className="admin-content"><Outlet/></div></main></div>;
}
