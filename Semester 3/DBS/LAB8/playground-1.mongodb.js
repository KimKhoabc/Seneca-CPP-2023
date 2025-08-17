//3
db.coffee.insertMany([
  { 
    _id: 1,
    name: "Espresso",
    type: "Arabica",
    origin: "Brazil",
    price: 3.5,
    availability: true,
    roast_date: new Date("2024-11-15")
  },
  { 
    _id: 2,
    name: "Latte",
    type: "Robusta",
    origin: "Vietnam",
    price: 4.0,
    availability: true,
    roast_date: new Date("2024-11-14")
  },
  { 
    _id: 3,
    name: "Mocha",
    type: "Arabica",
    origin: "Colombia",
    price: 4.5,
    availability: false,
    roast_date: new Date("2024-11-10")
  },
  {
    _id: 4, 
    name: "Americano", 
    type: "Arabica", 
    origin: "Ethiopia", 
    price: 3.0, 
    availability: true, 
    roast_date: new Date("2024-11-13") 
  },
  { 
    _id: 5, 
    name: "Cappuccino", 
    type: "Robusta", 
    origin: "India", 
    price: 4.2, 
    availability: true, 
    roast_date: new Date("2024-11-12") 
  },
  { 
    _id: 6,
    name: "Flat White", 
    type: "Arabica", 
    origin: "Peru", 
    price: 3.8, 
    availability: false, 
    roast_date: new Date("2024-11-11") 
  }
]);

db.coffee.insertOne({ 
  _id: 7, 
  name: "Macchiato", 
  type: "Arabica", 
  origin: "Kenya", 
  price: 4.8, 
  availability: true, 
  roast_date: new Date("2024-11-09"), 
  organic: true 
});
//4
db.coffee.find({ type: "Robusta"});
// db.coffee.find({ type: "Arabica" }, { name: 1, price: 1, _id: 0 });

//5
db.coffee.deleteOne({ _id: 3 });

//6
let deletedCoffee = { 
  name: "Mocha", 
  type: "Arabica", 
  origin: "Colombia", 
  price: 4.5, 
  availability: false, 
  roast_date: new Date("2024-11-10") 
};
db.coffee.insertOne(deletedCoffee);

//db.coffee.find({ name: "Mocha" });

//7
db.coffee.deleteMany({});

db.coffee.insertMany([
  {
    _id: 1,
    name: "Espresso",
    type: "Arabica",
    origin: "Brazil",
    price: 3.5,
    availability: true,
    roast_date: new Date("2024-11-15"),
    supplier: { name: "CoffeeWorld", contact: "contact@coffeeworld.com"}
  },
  {
    _id: 2,
    name: "Latte",
    type: "Robusta",
    origin: "Vietnam",
    price: 4.0,
    availability: true,
    roast_date: new Date("2024-11-14"),
    supplier: { name: "BeanMasters", contact: "info@beanmasters.com"}
  },
  {
    _id: 3,
    name: "Mocha",
    type: "Arabica",
    origin: "Colombia",
    price: 4.5,
    availability: false,
    roast_date: new Date("2024-11-10"),
    supplier: { name: "JavaSupply", contact: "support@javasupply.com"}
  },
  {
    _id: 4,
    name: "Americano",
    type: "Arabica",
    origin: "Ethiopia",
    price: 3.0,
    availability: true,
    roast_date: new Date("2024-11-13"),
    supplier: { name: "EthiopiaCoffee", contact: "ethiopia@coffee.com"}
  },
  {
    _id: 5,
    name: "Cappuccino",
    type: "Robusta",
    origin: "India",
    price: 4.2,
    availability: true,
    roast_date: new Date("2024-11-12"),
    supplier: { name: "SpiceBeans", contact: "help@spicebeans.com"}
  },
  {
    _id: 6,
    name: "Flat White",
    type: "Arabica",
    origin: "Peru",
    price: 3.8,
    availability: false,
    roast_date: new Date("2024-11-11"),
    supplier: { name: "PeruBeans", contact: "peru@beans.com"}
  }
]);

db.coffee.find();

//8
db.coffee.find({ "supplier.name": "CoffeeWorld" });
