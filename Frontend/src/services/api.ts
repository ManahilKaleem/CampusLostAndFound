import type { Activity, Claim, DashboardData, Item } from "../types";

const API_BASE = (import.meta.env.VITE_API_BASE_URL || "http://127.0.0.1:8080").replace(/\/$/, "");
const TOKEN_KEY = "clf_admin_session";

export function getToken() {
  return sessionStorage.getItem(TOKEN_KEY);
}
export function setToken(token: string) {
  sessionStorage.setItem(TOKEN_KEY, token);
}
export function clearToken() {
  sessionStorage.removeItem(TOKEN_KEY);
}

async function request<T>(path: string, options: RequestInit = {}, admin = false): Promise<T> {
  const headers = new Headers(options.headers || {});
  if (!(options.body instanceof FormData)) headers.set("Content-Type", "application/json");
  if (admin) {
    const token = getToken();
    if (token) headers.set("Authorization", `Bearer ${token}`);
  }
  const response = await fetch(`${API_BASE}${path}`, { ...options, headers });
  const raw = await response.text();
  let payload: any = null;
  try { payload = raw ? JSON.parse(raw) : null; } catch { payload = raw; }

  if (!response.ok) {
    if (response.status === 401 || response.status === 403) {
      clearToken();
      window.dispatchEvent(new CustomEvent("clf:unauthorized"));
    }
    const message = typeof payload === "object" && payload
      ? (payload.message || payload.error || `Request failed (${response.status})`)
      : `Request failed (${response.status})`;
    throw new Error(message);
  }
  return payload as T;
}

function unwrapArray<T>(value: any, keys: string[]): T[] {
  if (Array.isArray(value)) return value;
  for (const key of keys) if (Array.isArray(value?.[key])) return value[key];
  return [];
}

export const api = {
  health: () => request<any>("/api/health"),
  async publicFoundItems(): Promise<Item[]> {
    const data = await request<any>("/api/public/found-items");
    return unwrapArray<Item>(data, ["items", "data", "foundItems"]);
  },
  // IMPORTANT: confirm this request body against ClaimManager/ApiServer before production use.
  submitClaim: (body: Record<string, unknown>) =>
    request<any>("/api/public/claims", { method: "POST", body: JSON.stringify(body) }),

  // IMPORTANT: login response/token field and auth header must match AuthManager/ApiServer.
  async login(credentials: { username: string; password: string }) {
    const result = await request<any>("/api/admin/login", { method: "POST", body: JSON.stringify(credentials) });
    const token = result?.token ?? result?.sessionToken ?? result?.data?.token;
    if (typeof token === "string" && token.length) setToken(token);
    return result;
  },
  logout: async () => {
    try { await request<any>("/api/admin/logout", { method: "POST" }, true); }
    finally { clearToken(); }
  },
  async adminItems(): Promise<Item[]> {
    const data = await request<any>("/api/admin/items", {}, true);
    return unwrapArray<Item>(data, ["items", "data"]);
  },
  createItem: (body: Record<string, unknown>) =>
    request<any>("/api/admin/items", { method: "POST", body: JSON.stringify(body) }, true),
  updateItem: (id: string | number, body: Record<string, unknown>) =>
    request<any>(`/api/admin/items/${encodeURIComponent(String(id))}`, { method: "PUT", body: JSON.stringify(body) }, true),
  deleteItem: (id: string | number) =>
    request<any>(`/api/admin/items/${encodeURIComponent(String(id))}`, { method: "DELETE" }, true),
  async claims(): Promise<Claim[]> {
    const data = await request<any>("/api/admin/claims", {}, true);
    return unwrapArray<Claim>(data, ["claims", "data"]);
  },
  approveClaim: (id: string | number) =>
    request<any>(`/api/admin/claims/${encodeURIComponent(String(id))}/approve`, { method: "POST" }, true),
  rejectClaim: (id: string | number) =>
    request<any>(`/api/admin/claims/${encodeURIComponent(String(id))}/reject`, { method: "POST" }, true),
  async dashboard(): Promise<DashboardData> {
    return request<any>("/api/admin/dashboard", {}, true);
  },
  async activities(): Promise<Activity[]> {
    const data = await request<any>("/api/admin/activities", {}, true);
    return unwrapArray<Activity>(data, ["activities", "data"]);
  },
  undo: () => request<any>("/api/admin/undo", { method: "POST" }, true)
};
