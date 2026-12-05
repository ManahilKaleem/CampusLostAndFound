import { useEffect } from "react";
import { Navigate, Route, Routes, useNavigate } from "react-router-dom";
import { PublicShell, AdminShell } from "./components/Shell";
import { Home, FoundItems, ClaimPage } from "./pages/Public";
import { Login, Dashboard, ItemsAdmin, ClaimsAdmin, ActivitiesAdmin, UndoAdmin } from "./pages/Admin";
import { getToken } from "./services/api";

function RequireAdmin({ children }: { children: React.ReactNode }) {
  return getToken() ? <>{children}</> : <Navigate to="/admin/login" replace/>;
}
function AdminRoute() {
  return <RequireAdmin><AdminShell/></RequireAdmin>;
}
function UnauthorizedWatcher() {
  const navigate = useNavigate();
  useEffect(() => {
    const handler = () => navigate("/admin/login");
    window.addEventListener("clf:unauthorized", handler);
    return () => window.removeEventListener("clf:unauthorized", handler);
  }, [navigate]);
  return null;
}
export default function App() {
  return <><UnauthorizedWatcher/><Routes>
    <Route element={<PublicShell/>}><Route path="/" element={<Home/>}/><Route path="/found-items" element={<FoundItems/>}/><Route path="/claim/:id" element={<ClaimPage/>}/></Route>
    <Route path="/admin/login" element={<Login/>}/>
    <Route path="/admin" element={<Navigate to="/admin/dashboard" replace/>}/>
    <Route path="/admin" element={<AdminRoute/>}>
      <Route path="dashboard" element={<Dashboard/>}/><Route path="items" element={<ItemsAdmin/>}/><Route path="claims" element={<ClaimsAdmin/>}/><Route path="activities" element={<ActivitiesAdmin/>}/><Route path="undo" element={<UndoAdmin/>}/>
    </Route>
    <Route path="*" element={<Navigate to="/" replace/>}/>
  </Routes></>;
}
