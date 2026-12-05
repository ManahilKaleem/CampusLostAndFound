import type { ReactNode } from "react";
import { AlertCircle, CheckCircle2, LoaderCircle, PackageOpen } from "lucide-react";

export function Loading({ label = "Loading..." }: { label?: string }) {
  return <div className="state"><LoaderCircle className="spin" size={22} /><span>{label}</span></div>;
}
export function Empty({ title = "Nothing here yet", detail = "When real records become available, they will appear here.", icon }: { title?: string; detail?: string; icon?: ReactNode }) {
  return <div className="empty-state"><div className="empty-icon">{icon || <PackageOpen size={25} />}</div><h3>{title}</h3><p>{detail}</p></div>;
}
export function ErrorState({ message, retry }: { message: string; retry?: () => void }) {
  return <div className="error-state"><AlertCircle size={22}/><div><strong>Could not load data</strong><p>{message}</p>{retry && <button className="btn btn-small btn-outline" onClick={retry}>Try again</button>}</div></div>;
}
export function Notice({ children, kind = "success" }: { children: ReactNode; kind?: "success" | "error" }) {
  return <div className={`notice ${kind}`} role="status">{kind === "success" ? <CheckCircle2 size={17}/> : <AlertCircle size={17}/>}<span>{children}</span></div>;
}
