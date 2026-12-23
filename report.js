const { db, day } = require("./_db");
function summarise(rows) {
  if (!rows.length) return null;
  const max = a => a.reduce((m, v) => Math.max(m, v), -Infinity), avg = a => a.length ? +(a.reduce((s, v) => s + v, 0) / a.length).toFixed(1) : null;
  return {
    readings: rows.length, minutes: Math.round(rows.length / 2),
    avgPressure: avg(rows.map(r => r.p)), maxPressure: max(rows.map(r => r.p)),
    warning: rows.filter(r => r.s === "WARNING").length, critical: rows.filter(r => r.s === "CRITICAL").length,
    avgTemp: avg(rows.map(r => r.t).filter(Number.isFinite)),
    maxDust: [0, 1, 2].map(i => max(rows.map(r => r.d[i]))),
    mistStarts: rows.filter((r, i) => r.m && !(i && rows[i - 1].m)).length,
    drift: rows.filter(r => r.e >= 60 && r.w >= 45 && r.w <= 135).length
  };
}
module.exports = async (req, res) => {
  const date = /^\d{4}-\d{2}-\d{2}$/.test(req.query.date) ? req.query.date : day();
  try {
    const load = async d => summarise((await db("LRANGE", "fw:" + d, 0, -1)).map(x => JSON.parse(x)));
    const prev = new Date(Date.parse(date) - 864e5).toISOString().slice(0, 10);
    res.status(200).json({ date, today: await load(date), yesterday: await load(prev) });
  } catch (e) { res.status(500).json({ error: "Report unavailable. Check the database connection." }); }
};
module.exports.summarise = summarise;
