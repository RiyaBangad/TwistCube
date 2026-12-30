import { useEffect, useState } from "react";
import Home from "./pages/Home";
import Studio from "./pages/Studio";
import Compare from "./pages/Compare";

export default function App() {
  const [page, setPage] = useState(location.hash);
  useEffect(() => {
    const change = () => setPage(location.hash);
    addEventListener("hashchange", change);
    return () => removeEventListener("hashchange", change);
  }, []);
  return (<>
    <nav><a href="#"><svg viewBox="0 0 24 24" width="22" aria-hidden="true"><path d="M12 2l9 5-9 5-9-5z" fill="#a99cff"/><path d="M3 7l9 5v10l-9-5z" fill="#7c66f5"/><path d="M21 7l-9 5v10l9-5z" fill="#4b3bb5"/></svg>TwistCube</a>
      <a href="#studio" aria-current={page === "#studio" ? "page" : undefined}>Solver Studio</a>
      <a href="#compare" aria-current={page === "#compare" ? "page" : undefined}>Comparison</a>
    </nav>
    {page === "#studio" ? <Studio /> : page === "#compare" ? <Compare /> : <Home />}
  </>);
}
