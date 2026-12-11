import http from 'k6/http';
import { check } from 'k6';

const BASE = __ENV.BASE || 'http://127.0.0.1:8080';
export const options = { vus: 50, duration: '30s' };

export function setup() {
  const codes = [];
  for (let i = 0; i < 1000; i++)
    codes.push(http.post(`${BASE}/shorten`, `https://example.com/page/${i}`).body);
  return codes;
}

export default function (codes) {
  const code = codes[Math.floor(Math.random() * codes.length)];
  const res = http.get(`${BASE}/${code}`, { redirects: 0, tags: { name: 'redirect' } });
  check(res, { 'is 302': (r) => r.status === 302 });
}
