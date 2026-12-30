import { useMemo, useRef } from "react";
import { Canvas, useFrame } from "@react-three/fiber";
import { OrbitControls } from "@react-three/drei";
import { Group, Quaternion, Vector3 } from "three";
import { FACES, stickers, turnOf, V } from "./geometry";
export const COLORS = ["#f4f4f5", "#d7263d", "#159957", "#ffd23f", "#f77f00", "#1d63d8"];
type Props = { n: number; state: string; turn: string | null; speed: number; onDone: () => void; onPick?: (i: number) => void; spin?: boolean };

function Scene({ n, state, turn, speed, onDone, onPick }: Props) {
  const layer = useRef<Group | null>(null), progress = useRef(0);
  const all = useMemo(() => stickers(n), [n]);
  const info = turn ? turnOf(turn, n) : null;
  useFrame((_, dt) => {
    if (!info || !layer.current || progress.current >= 1) return;
    progress.current = Math.min(1, progress.current + Math.min(dt, 0.05) * speed);
    layer.current.setRotationFromAxisAngle(new Vector3(...info.axis), info.angle * progress.current);
    if (progress.current === 1) onDone();
  });
  const cubies = new Map<string, { pos: V; list: number[] }>();
  all.forEach((s, i) => {
    const key = s.cubie.join();
    if (!cubies.has(key)) cubies.set(key, { pos: s.cubie, list: [] });
    cubies.get(key)!.list.push(i);
  });
  const draw = (moving: boolean) => [...cubies].filter(([, c]) => !!info?.inLayer(c.pos) === moving).map(([key, c]) => (
    <group key={key} position={c.pos}>
      <mesh><boxGeometry args={[0.98, 0.98, 0.98]} /><meshStandardMaterial color="#0b0b10" /></mesh>
      {c.list.map(i => (
        <mesh key={i} position={all[i].normal.map(v => v * 0.496) as V}
          quaternion={new Quaternion().setFromUnitVectors(new Vector3(0, 0, 1), new Vector3(...all[i].normal))}
          onClick={e => { e.stopPropagation(); if (e.delta < 4) onPick?.(i); }}>
          <planeGeometry args={[0.86, 0.86]} />
          <meshStandardMaterial color={COLORS[FACES.indexOf(state[i])]} roughness={0.4} />
        </mesh>))}
    </group>));
  // Keyed by turn so each animation starts from zero rotation.
  return <><group key={"l" + turn} ref={el => { if (el && layer.current !== el) { layer.current = el; progress.current = 0; } }}>{draw(true)}</group>{draw(false)}</>;
}

export default function Cube3D(p: Props) {
  return (
    <Canvas camera={{ position: [4, 3.5, 5], fov: 42 }}>
      <ambientLight intensity={1.4} /><directionalLight position={[5, 8, 6]} intensity={1.6} />
      <group scale={3 / p.n}><Scene key={p.n} {...p} /></group>
      <OrbitControls autoRotate={p.spin} autoRotateSpeed={1.5} enableZoom={!p.spin} enablePan={false} minDistance={5} maxDistance={12} />
    </Canvas>);
}
