const { db, day } = require("./_db");
module.exports = async (req, res) => {
  if (req.method !== "POST") return res.status(405).json({ error: "POST only" });
  if (!process.env.INGEST_KEY || req.headers["x-key"] !== process.env.INGEST_KEY) return res.status(401).json({ error: "Wrong key" });
  const b = req.body || {};
  if (!Number.isFinite(b.pressure_pa) || !Array.isArray(b.dust) || b.dust.length !== 3) return res.status(400).json({ error: "Bad reading" });
  try {
    const key = "fw:" + day();
    await db("RPUSH", key, JSON.stringify({ p: b.pressure_pa, t: b.temperature, s: String(b.status).slice(0, 20), d: b.dust.map(Number), e: Number(b.edge), w: Number(b.wind), m: !!b.mist }));
    await db("EXPIRE", key, 2592000); // keep 30 days
    res.status(200).json({ ok: true });
  } catch (e) { res.status(500).json({ error: "Could not save" }); }
};
