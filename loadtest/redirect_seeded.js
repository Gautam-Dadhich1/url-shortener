// Redirect load test over the 5M rows from seed.sql.
// HOT=0.8 sends 80% of requests to 10,000 popular links; HOT=0 is uniform.
import http from 'k6/http';
import { check } from 'k6';

const BASE = __ENV.BASE || 'http://127.0.0.1:8080';
const HOT = Number(__ENV.HOT || 0.8);
const FIRST = 100000, TOTAL = 5000000, HOT_KEYS = 10000;
const ALPHABET = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz';

export const options = {
  vus: 50,
  duration: '30s',
  summaryTrendStats: ['avg', 'med', 'p(95)', 'p(99)'],
};

function encode(n) {
  let s = '';
  do { s = ALPHABET[n % 62] + s; n = Math.floor(n / 62); } while (n > 0);
  return s;
}

export default function () {
  const range = Math.random() < HOT ? HOT_KEYS : TOTAL;
  const code = encode(FIRST + Math.floor(Math.random() * range));
  const res = http.get(`${BASE}/${code}`, { redirects: 0, tags: { name: 'redirect' } });
  check(res, { 'is 302': (r) => r.status === 302 });
}
