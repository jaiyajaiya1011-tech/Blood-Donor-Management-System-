import { useState } from "react";
import "./App.css";

type Donor = {
  id: number;
  name: string;
  age: string;
  bloodGroup: string;
  phone: string;
  city: string;
};

function App() {
  const [donors, setDonors] = useState<Donor[]>([]);
  const [search, setSearch] = useState("");
  const [form, setForm] = useState({
    name: "",
    age: "",
    bloodGroup: "O+",
    phone: "",
    city: "",
  });

  const [showForm, setShowForm] = useState(false);

  const addDonor = (e: React.FormEvent) => {
    e.preventDefault();

    setDonors([
      ...donors,
      { ...form, id: Date.now() },
    ]);

    setForm({
      name: "",
      age: "",
      bloodGroup: "O+",
      phone: "",
      city: "",
    });

    setShowForm(false);
  };

  const filteredDonors = donors.filter((donor) =>
    `${donor.name} ${donor.bloodGroup} ${donor.city}`
      .toLowerCase()
      .includes(search.toLowerCase())
  );

  const deleteDonor = (id: number) => {
    setDonors(donors.filter((donor) => donor.id !== id));
  };

  return (
    <div className="app">
      <header>
        <h1>🩸 LifeDrop</h1>
        <p>Blood Donor Management System</p>
      </header>

      <main>
        <section className="hero">
          <div>
            <h2>Every Drop Can Save a Life</h2>
            <p>Connect blood donors with people in need.</p>
          </div>
          <button onClick={() => setShowForm(!showForm)}>
            + Register Donor
          </button>
        </section>

        <section className="stats">
          <div className="stat-card">
            <h3>{donors.length}</h3>
            <p>Total Donors</p>
          </div>
          <div className="stat-card">
            <h3>{new Set(donors.map((d) => d.bloodGroup)).size}</h3>
            <p>Blood Groups</p>
          </div>
          <div className="stat-card">
            <h3>{new Set(donors.map((d) => d.city.toLowerCase())).size}</h3>
            <p>Cities Covered</p>
          </div>
        </section>

        {showForm && (
          <form className="donor-form" onSubmit={addDonor}>
            <h2>Register New Donor</h2>

            <input
              placeholder="Full Name"
              required
              value={form.name}
              onChange={(e) => setForm({ ...form, name: e.target.value })}
            />

            <input
              placeholder="Age"
              type="number"
              min="18"
              required
              value={form.age}
              onChange={(e) => setForm({ ...form, age: e.target.value })}
            />

            <select
              value={form.bloodGroup}
              onChange={(e) => setForm({ ...form, bloodGroup: e.target.value })}
            >
              {["A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"].map((group) => (
                <option key={group}>{group}</option>
              ))}
            </select>

            <input
              placeholder="Phone Number"
              type="tel"
              required
              value={form.phone}
              onChange={(e) => setForm({ ...form, phone: e.target.value })}
            />

            <input
              placeholder="City"
              required
              value={form.city}
              onChange={(e) => setForm({ ...form, city: e.target.value })}
            />

            <button type="submit">Save Donor</button>
          </form>
        )}

        <section className="directory">
          <h2>Donor Directory</h2>

          <input
            className="search"
            placeholder="Search name, blood group or city..."
            value={search}
            onChange={(e) => setSearch(e.target.value)}
          />

          <div className="donor-list">
            {filteredDonors.map((donor) => (
              <div className="donor-card" key={donor.id}>
                <span className="blood">{donor.bloodGroup}</span>
                <div>
                  <h3>{donor.name}</h3>
                  <p>{donor.age} years · {donor.city}</p>
                  <p>{donor.phone}</p>
                </div>
                <button
                  className="delete"
                  onClick={() => deleteDonor(donor.id)}
                >
                  Delete
                </button>
              </div>
            ))}

            {filteredDonors.length === 0 && (
              <p className="empty">No donors found. Register your first donor!</p>
            )}
          </div>
        </section>
      </main>

      <footer>LifeDrop · Connecting Donors, Saving Lives ❤️</footer>
    </div>
  );
}

export default App;