-- The table of the sample in PostgreSQL. Run it with psql, which reads the generated functions:
--   psql -v ON_ERROR_STOP=1 -f schema.pg.sql
\ir generated/orders.pg.sql

CREATE TABLE orders (
    id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    qty integer NOT NULL,
    unit_price integer NOT NULL,
    max_total integer,
    coupon text NOT NULL DEFAULT '',
    total integer GENERATED ALWAYS AS (order_total(qty, unit_price, max_total, coupon)) STORED,
    -- A constraint accepts NULL, so IS TRUE is necessary.
    CONSTRAINT order_is_valid CHECK (order_valid(qty, unit_price, max_total, coupon) IS TRUE)
);
