export async function api<T>(path: string, body?: unknown): Promise<T> {
  const res = await fetch("/api" + path, body ? { method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(body) } : undefined);
  const data = await res.json().catch(() => null);
  if (!res.ok || !data) throw new Error(typeof data?.detail === "string" ? data.detail : res.status === 422 ? "The request was not valid." : "Cannot complete the request. Is the backend running?");
  return data as T;
}
